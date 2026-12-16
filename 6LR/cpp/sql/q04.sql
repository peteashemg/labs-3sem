-- Запрос 4. Пары обуви, превысившие ресурс (GROUP BY + HAVING)
SELECT s.brand, s.model, SUM(w.distance_km) AS total_km, s.max_km
FROM shoes s
JOIN workout_shoes ws ON ws.shoe_id = s.shoe_id
JOIN workouts w ON w.workout_id = ws.workout_id
GROUP BY s.shoe_id, s.brand, s.model, s.max_km
HAVING SUM(w.distance_km) > s.max_km;
