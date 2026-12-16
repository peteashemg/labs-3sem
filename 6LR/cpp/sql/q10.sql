-- Запрос 10. Поиск дубликатов: несколько тренировок одного бегуна в один день (HAVING COUNT)
SELECT user_id, workout_date, COUNT(*) AS cnt
FROM workouts
GROUP BY user_id, workout_date
HAVING COUNT(*) > 1;
