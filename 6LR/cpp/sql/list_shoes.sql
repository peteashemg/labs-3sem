SELECT s.shoe_id, u.name, s.brand, s.model, s.max_km
FROM shoes s
JOIN users u ON u.user_id = s.user_id
ORDER BY s.shoe_id;
