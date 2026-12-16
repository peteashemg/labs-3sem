// ЛР6. Дневник учета тренировок и обуви бегунов: клиент PostgreSQL на C++.
// Графический интерфейс: Qt6 Widgets. Доступ к БД: libpqxx. SQL хранится в каталоге sql/.
#include "db.hpp"

#include <QApplication>
#include <QComboBox>
#include <QDate>
#include <QFormLayout>
#include <QHeaderView>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QStringList>
#include <QTabWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QWidget>

#include <cstdlib>
#include <exception>
#include <memory>
#include <string>
#include <vector>

#ifndef RUNLOG_SQL_DIR
#define RUNLOG_SQL_DIR "sql"
#endif

namespace {

struct Report {
    QString title;
    std::string file;
};

// 10 запросов: в коде только заголовки и имена файлов
const std::vector<Report> kReports = {
    {"1. Тренировки с типом (INNER JOIN)", "q01.sql"},
    {"2. Тренировки и обувь, включая без обуви (LEFT JOIN)", "q02.sql"},
    {"3. Пробег по каждой паре обуви (GROUP BY, SUM)", "q03.sql"},
    {"4. Пары, превысившие ресурс (HAVING)", "q04.sql"},
    {"5. Средняя дистанция по типам за период (WHERE, AVG)", "q05.sql"},
    {"6. Тренировки за последние 30 дней (WHERE, INTERVAL)", "q06.sql"},
    {"7. Бегуны без тренировок (LEFT JOIN, IS NULL)", "q07.sql"},
    {"8. Тренировки длиннее средней (подзапрос)", "q08.sql"},
    {"9. Тренировки по месяцам (DATE_TRUNC, GROUP BY)", "q09.sql"},
    {"10. Дубликаты: >1 тренировки в день (HAVING COUNT)", "q10.sql"},
};

std::unique_ptr<Db> gDb;

// Перехват ошибок БД и показ их пользователю
template <typename F>
void guarded(QWidget* parent, F&& f) {
    try {
        f();
    } catch (const std::exception& e) {
        QMessageBox::critical(parent, "Ошибка БД", QString::fromUtf8(e.what()));
    }
}

// Вывод результата запроса в таблицу
void showResult(QTableWidget* table, const pqxx::result& r) {
    const int rows = static_cast<int>(r.size());
    const int cols = static_cast<int>(r.columns());
    table->clear();
    table->setRowCount(rows);
    table->setColumnCount(cols);

    QStringList headers;
    for (int c = 0; c < cols; ++c)
        headers << QString::fromUtf8(r.column_name(c));
    table->setHorizontalHeaderLabels(headers);

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j) {
            const auto field = r[i][j];
            table->setItem(i, j, new QTableWidgetItem(
                field.is_null() ? QString() : QString::fromUtf8(field.c_str())));
        }
    table->resizeColumnsToContents();
}

// Выпадающий список: подпись - 2-й столбец, id - 1-й столбец
void fillCombo(QComboBox* box, const pqxx::result& r, bool withNone = false) {
    box->clear();
    if (withNone)
        box->addItem("— без обуви —", -1);
    for (int i = 0; i < static_cast<int>(r.size()); ++i)
        box->addItem(QString::fromUtf8(r[i][1].c_str()), r[i][0].as<int>());
}

// ---------- Вкладка "Тренировки" ----------
QWidget* workoutsTab(Db& db) {
    auto* page = new QWidget;
    auto* userBox = new QComboBox;
    auto* typeBox = new QComboBox;
    auto* shoeBox = new QComboBox;
    auto* dateEdit = new QLineEdit(QDate::currentDate().toString("yyyy-MM-dd"));
    auto* distEdit = new QLineEdit;
    distEdit->setPlaceholderText("например 10.5");
    auto* durEdit = new QLineEdit;
    durEdit->setPlaceholderText("минуты");
    auto* notesEdit = new QLineEdit;
    auto* table = new QTableWidget;
    auto* addBtn = new QPushButton("Добавить тренировку");

    auto reload = [&db, userBox, typeBox, shoeBox, table]() {
        guarded(table, [&] {
            fillCombo(userBox, db.query("options_users.sql"));
            fillCombo(typeBox, db.query("options_types.sql"));
            fillCombo(shoeBox, db.query("options_shoes.sql"), true);
            showResult(table, db.query("q01.sql"));
        });
    };

    QObject::connect(addBtn, &QPushButton::clicked, page,
        [&db, userBox, typeBox, shoeBox, dateEdit, distEdit, durEdit, notesEdit, page, reload]() {
            guarded(page, [&] {
                const QDate date = QDate::fromString(dateEdit->text(), "yyyy-MM-dd");
                bool okDist = false;
                bool okDur = false;
                const double dist = distEdit->text().toDouble(&okDist);
                const int dur = durEdit->text().toInt(&okDur);
                if (!date.isValid() || !okDist || !okDur || dist <= 0 || dur <= 0 ||
                    userBox->currentIndex() < 0 || typeBox->currentIndex() < 0) {
                    QMessageBox::warning(page, "Проверка",
                        "Заполните пользователя, тип, дату (ГГГГ-ММ-ДД), дистанцию и длительность.");
                    return;
                }
                const int userId = userBox->currentData().toInt();
                const int typeId = typeBox->currentData().toInt();
                const int shoeId = shoeBox->currentData().toInt();
                const std::string dateS = date.toString("yyyy-MM-dd").toStdString();
                const std::string distS = QString::number(dist, 'f', 2).toStdString();
                const std::string notes = notesEdit->text().toStdString();

                // Тренировка и связь с обувью вставляются в одной транзакции
                db.transaction([&](pqxx::work& tx) {
                    pqxx::result r = tx.exec_params(db.sql("insert_workout.sql"),
                                                    userId, typeId, dateS, distS, dur, notes);
                    if (shoeId >= 0)
                        tx.exec_params(db.sql("insert_workout_shoe.sql"),
                                       r[0][0].as<int>(), shoeId);
                    return 0;
                });

                distEdit->clear();
                durEdit->clear();
                notesEdit->clear();
                reload();
            });
        });

    reload();

    auto* form = new QFormLayout;
    form->addRow("Пользователь", userBox);
    form->addRow("Дата (ГГГГ-ММ-ДД)", dateEdit);
    form->addRow("Тип", typeBox);
    form->addRow("Дистанция, км", distEdit);
    form->addRow("Длительность, мин", durEdit);
    form->addRow("Обувь", shoeBox);
    form->addRow("Заметки", notesEdit);

    auto* layout = new QVBoxLayout(page);
    layout->addLayout(form);
    layout->addWidget(addBtn);
    layout->addWidget(table);
    return page;
}

// ---------- Вкладка "Обувь" ----------
QWidget* shoesTab(Db& db) {
    auto* page = new QWidget;
    auto* userBox = new QComboBox;
    auto* brandEdit = new QLineEdit;
    auto* modelEdit = new QLineEdit;
    auto* maxEdit = new QLineEdit("800");
    auto* table = new QTableWidget;
    auto* addBtn = new QPushButton("Добавить обувь");

    auto reload = [&db, userBox, table, page]() {
        guarded(page, [&] {
            fillCombo(userBox, db.query("options_users.sql"));
            showResult(table, db.query("list_shoes.sql"));
        });
    };

    QObject::connect(addBtn, &QPushButton::clicked, page,
        [&db, userBox, brandEdit, modelEdit, maxEdit, page, reload]() {
            guarded(page, [&] {
                bool okMax = false;
                const double maxKm = maxEdit->text().toDouble(&okMax);
                const QString brand = brandEdit->text().trimmed();
                const QString model = modelEdit->text().trimmed();
                if (userBox->currentIndex() < 0 || !okMax || maxKm <= 0 ||
                    brand.isEmpty() || model.isEmpty()) {
                    QMessageBox::warning(page, "Проверка",
                        "Выберите пользователя, укажите бренд, модель и ресурс (км).");
                    return;
                }
                db.query("insert_shoe.sql",
                         userBox->currentData().toInt(),
                         brand.toStdString(),
                         model.toStdString(),
                         QString::number(maxKm, 'f', 1).toStdString());
                brandEdit->clear();
                modelEdit->clear();
                reload();
            });
        });

    reload();

    auto* form = new QFormLayout;
    form->addRow("Пользователь", userBox);
    form->addRow("Бренд", brandEdit);
    form->addRow("Модель", modelEdit);
    form->addRow("Ресурс, км", maxEdit);

    auto* layout = new QVBoxLayout(page);
    layout->addLayout(form);
    layout->addWidget(addBtn);
    layout->addWidget(table);
    return page;
}

// ---------- Вкладка "Пользователи" ----------
QWidget* usersTab(Db& db) {
    auto* page = new QWidget;
    auto* nameEdit = new QLineEdit;
    auto* emailEdit = new QLineEdit;
    auto* table = new QTableWidget;
    auto* addBtn = new QPushButton("Добавить пользователя");

    auto reload = [&db, table, page]() {
        guarded(page, [&] { showResult(table, db.query("list_users.sql")); });
    };

    QObject::connect(addBtn, &QPushButton::clicked, page,
        [&db, nameEdit, emailEdit, page, reload]() {
            guarded(page, [&] {
                const QString name = nameEdit->text().trimmed();
                const QString email = emailEdit->text().trimmed();
                if (name.isEmpty() || email.isEmpty()) {
                    QMessageBox::warning(page, "Проверка", "Укажите имя и email.");
                    return;
                }
                db.query("insert_user.sql", name.toStdString(), email.toStdString());
                nameEdit->clear();
                emailEdit->clear();
                reload();
            });
        });

    reload();

    auto* form = new QFormLayout;
    form->addRow("Имя", nameEdit);
    form->addRow("Email", emailEdit);

    auto* layout = new QVBoxLayout(page);
    layout->addLayout(form);
    layout->addWidget(addBtn);
    layout->addWidget(table);
    return page;
}

// ---------- Вкладка "Отчеты" (10 запросов) ----------
QWidget* reportsTab(Db& db) {
    auto* page = new QWidget;
    auto* box = new QComboBox;
    auto* table = new QTableWidget;
    for (const auto& rep : kReports)
        box->addItem(rep.title);

    auto show = [&db, box, table, page]() {
        const int i = box->currentIndex();
        if (i < 0) return;
        guarded(page, [&] {
            showResult(table, db.query(kReports[static_cast<size_t>(i)].file));
        });
    };

    QObject::connect(box, qOverload<int>(&QComboBox::currentIndexChanged), page,
                     [show](int) { show(); });
    show();

    auto* layout = new QVBoxLayout(page);
    layout->addWidget(box);
    layout->addWidget(table);
    return page;
}

} // namespace

int main(int argc, char** argv) {
    QApplication app(argc, argv);

    // Строка подключения: из переменной окружения RUNLOG_DSN или значение по умолчанию
    const char* env = std::getenv("RUNLOG_DSN");
    const std::string conninfo = env ? env
        : "host=localhost port=5432 dbname=runlog user=runner password=runner";

    try {
        gDb = std::make_unique<Db>(conninfo, RUNLOG_SQL_DIR);
    } catch (const std::exception& e) {
        QMessageBox::critical(nullptr, "Ошибка подключения", QString::fromUtf8(e.what()));
        return 1;
    }

    Db& db = *gDb;
    QTabWidget tabs;
    tabs.addTab(workoutsTab(db), "Тренировки");
    tabs.addTab(shoesTab(db), "Обувь");
    tabs.addTab(usersTab(db), "Пользователи");
    tabs.addTab(reportsTab(db), "Отчёты (10 запросов)");
    tabs.setWindowTitle("Дневник тренировок и обуви бегуна");
    tabs.resize(1100, 680);
    tabs.show();

    return app.exec();
}
