-- Запрос 5. Средняя дистанция по типам тренировок за период (WHERE BETWEEN, AVG, COUNT)
SELECT t.name, ROUND(AVG(w.distance_km), 2) AS avg_km, COUNT(*) AS runs
FROM workouts w
JOIN workout_types t ON t.type_id = w.type_id
WHERE w.workout_date BETWEEN '2026-11-01' AND '2026-12-31'
GROUP BY t.name
ORDER BY avg_km DESC;
