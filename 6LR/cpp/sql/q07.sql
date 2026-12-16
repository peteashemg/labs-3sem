-- Запрос 7. Бегуны без тренировок (LEFT JOIN + IS NULL)
SELECT u.name, u.email
FROM users u
LEFT JOIN workouts w ON w.user_id = u.user_id
WHERE w.workout_id IS NULL;
