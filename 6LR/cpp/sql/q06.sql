-- Запрос 6. Тренировки за последние 30 дней (WHERE, INTERVAL)
SELECT u.name, w.workout_date, w.distance_km, w.duration_min
FROM workouts w
JOIN users u ON u.user_id = w.user_id
WHERE w.workout_date >= CURRENT_DATE - INTERVAL '30 days'
ORDER BY w.workout_date DESC;
