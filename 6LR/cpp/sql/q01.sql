-- Запрос 1. Тренировки с названием типа и именем бегуна (INNER JOIN, ORDER BY)
SELECT w.workout_date, u.name, t.name AS type, w.distance_km, w.duration_min
FROM workouts w
JOIN users u ON u.user_id = w.user_id
JOIN workout_types t ON t.type_id = w.type_id
ORDER BY w.workout_date DESC;
