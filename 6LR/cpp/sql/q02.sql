-- Запрос 2. Все тренировки и обувь, включая без обуви (LEFT JOIN, два уровня)
SELECT w.workout_date, w.distance_km, s.brand, s.model
FROM workouts w
LEFT JOIN workout_shoes ws ON ws.workout_id = w.workout_id
LEFT JOIN shoes s ON s.shoe_id = ws.shoe_id
ORDER BY w.workout_date DESC;
