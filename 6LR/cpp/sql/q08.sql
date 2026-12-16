-- Запрос 8. Тренировки длиннее средней дистанции (подзапрос)
SELECT w.workout_date, u.name, w.distance_km
FROM workouts w
JOIN users u ON u.user_id = w.user_id
WHERE w.distance_km > (SELECT AVG(distance_km) FROM workouts)
ORDER BY w.distance_km DESC;
