-- Запрос 3. Суммарный пробег по каждой паре обуви (GROUP BY, SUM, COALESCE)
SELECT s.brand, s.model, COALESCE(SUM(w.distance_km), 0) AS total_km, s.max_km
FROM shoes s
LEFT JOIN workout_shoes ws ON ws.shoe_id = s.shoe_id
LEFT JOIN workouts w ON w.workout_id = ws.workout_id
GROUP BY s.shoe_id, s.brand, s.model, s.max_km
ORDER BY total_km DESC;
