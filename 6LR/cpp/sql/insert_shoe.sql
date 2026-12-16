INSERT INTO shoes (user_id, brand, model, purchase_date, max_km)
VALUES ($1, $2, $3, CURRENT_DATE, $4::numeric);
