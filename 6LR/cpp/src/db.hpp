#pragma once

#include <pqxx/pqxx>

#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

// Доступ к PostgreSQL (libpqxx).
// Правила:
//  - SQL-текст читается из файлов каталога sql/, в C++ запросов нет;
//  - все значения, введенные пользователем, передаются параметрами $1, $2, ...
//    (exec_params), конкатенации строк с данными нет => SQL-инъекций нет.
class Db {
public:
    Db(const std::string& conninfo, std::filesystem::path sqlDir)
        : conn_(std::make_unique<pqxx::connection>(conninfo)),
          dir_(std::move(sqlDir)) {}

    // Текст запроса из файла
    std::string sql(const std::string& file) const {
        std::ifstream in(dir_ / file);
        if (!in)
            throw std::runtime_error("Не найден файл запроса: " + (dir_ / file).string());
        std::ostringstream ss;
        ss << in.rdbuf();
        return ss.str();
    }

    // Один запрос из файла с параметрами, в своей транзакции
    template <typename... Args>
    pqxx::result query(const std::string& file, Args&&... args) {
        pqxx::work tx(*conn_);
        pqxx::result r = tx.exec_params(sql(file), std::forward<Args>(args)...);
        tx.commit();
        return r;
    }

    // Несколько операций в одной транзакции: либо все, либо ничего
    template <typename F>
    auto transaction(F&& f) {
        pqxx::work tx(*conn_);
        auto result = f(tx);
        tx.commit();
        return result;
    }

private:
    std::unique_ptr<pqxx::connection> conn_;
    std::filesystem::path dir_;
};
