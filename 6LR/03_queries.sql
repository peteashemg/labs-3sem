-- ЛР6. 10 запросов к БД. Тексты совпадают с массивом reports в main.go.

-- Запрос 1. Тренировки с названием типа и именем бегуна (INNER JOIN, ORDER BY)
SELECT w.workout_date, u.name, t.name AS type, w.distance_km, w.duration_min
FROM workouts w
JOIN users u ON u.user_id = w.user_id
JOIN workout_types t ON t.type_id = w.type_id
ORDER BY w.workout_date DESC;

-- Запрос 2. Все тренировки и обувь, включая тренировки без обуви (LEFT JOIN, два уровня)
SELECT w.workout_date, w.distance_km, s.brand, s.model
FROM workouts w
LEFT JOIN workout_shoes ws ON ws.workout_id = w.workout_id
LEFT JOIN shoes s ON s.shoe_id = ws.shoe_id
ORDER BY w.workout_date DESC;

-- Запрос 3. Суммарный пробег по каждой паре обуви (GROUP BY, SUM, COALESCE)
SELECT s.brand, s.model, COALESCE(SUM(w.distance_km), 0) AS total_km, s.max_km
FROM shoes s
LEFT JOIN workout_shoes ws ON ws.shoe_id = s.shoe_id
LEFT JOIN workouts w ON w.workout_id = ws.workout_id
GROUP BY s.shoe_id, s.brand, s.model, s.max_km
ORDER BY total_km DESC;

-- Запрос 4. Пары обуви, превысившие ресурс (GROUP BY + HAVING)
SELECT s.brand, s.model, SUM(w.distance_km) AS total_km, s.max_km
FROM shoes s
JOIN workout_shoes ws ON ws.shoe_id = s.shoe_id
JOIN workouts w ON w.workout_id = ws.workout_id
GROUP BY s.shoe_id, s.brand, s.model, s.max_km
HAVING SUM(w.distance_km) > s.max_km;

-- Запрос 5. Средняя дистанция по типам тренировок за период (WHERE BETWEEN, AVG, COUNT)
SELECT t.name, ROUND(AVG(w.distance_km), 2) AS avg_km, COUNT(*) AS runs
FROM workouts w
JOIN workout_types t ON t.type_id = w.type_id
WHERE w.workout_date BETWEEN '2026-11-01' AND '2026-12-31'
GROUP BY t.name
ORDER BY avg_km DESC;

-- Запрос 6. Тренировки за последние 30 дней (WHERE с интервалом)
SELECT u.name, w.workout_date, w.distance_km, w.duration_min
FROM workouts w
JOIN users u ON u.user_id = w.user_id
WHERE w.workout_date >= CURRENT_DATE - INTERVAL '30 days'
ORDER BY w.workout_date DESC;

-- Запрос 7. Бегуны без тренировок (LEFT JOIN + IS NULL)
SELECT u.name, u.email
FROM users u
LEFT JOIN workouts w ON w.user_id = u.user_id
WHERE w.workout_id IS NULL;

-- Запрос 8. Тренировки длиннее средней дистанции по всем тренировкам (подзапрос)
SELECT w.workout_date, u.name, w.distance_km
FROM workouts w
JOIN users u ON u.user_id = w.user_id
WHERE w.distance_km > (SELECT AVG(distance_km) FROM workouts)
ORDER BY w.distance_km DESC;

-- Запрос 9. Количество тренировок и километраж по месяцам (DATE_TRUNC, GROUP BY)
SELECT TO_CHAR(DATE_TRUNC('month', workout_date), 'YYYY-MM') AS month,
       COUNT(*) AS runs,
       SUM(distance_km) AS total_km
FROM workouts
GROUP BY DATE_TRUNC('month', workout_date)
ORDER BY month;

-- Запрос 10. Поиск дубликатов: несколько тренировок одного бегуна в один день (HAVING COUNT)
SELECT user_id, workout_date, COUNT(*) AS cnt
FROM workouts
GROUP BY user_id, workout_date
HAVING COUNT(*) > 1;
