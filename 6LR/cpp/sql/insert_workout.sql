INSERT INTO workouts (user_id, type_id, workout_date, distance_km, duration_min, notes)
VALUES ($1, $2, $3::date, $4::numeric, $5, NULLIF($6, ''))
RETURNING workout_id;
