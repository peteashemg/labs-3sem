-- Запрос 9. Количество тренировок и километраж по месяцам (DATE_TRUNC, GROUP BY)
SELECT TO_CHAR(DATE_TRUNC('month', workout_date), 'YYYY-MM') AS month,
       COUNT(*) AS runs,
       SUM(distance_km) AS total_km
FROM workouts
GROUP BY DATE_TRUNC('month', workout_date)
ORDER BY month;
