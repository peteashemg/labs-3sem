-- ЛР6. Дневник учета тренировок и обуви бегунов
-- СУБД: PostgreSQL 14+
-- Создание БД (выполнить от суперпользователя):
--   CREATE DATABASE runlog;
--   CREATE USER runner WITH PASSWORD 'runner';
--   GRANT ALL PRIVILEGES ON DATABASE runlog TO runner;
--   ALTER DATABASE runlog OWNER TO runner;

DROP TABLE IF EXISTS workout_shoes;
DROP TABLE IF EXISTS workouts;
DROP TABLE IF EXISTS shoes;
DROP TABLE IF EXISTS workout_types;
DROP TABLE IF EXISTS users;

-- 1. Бегуны
CREATE TABLE users (
    user_id     SERIAL PRIMARY KEY,
    name        VARCHAR(100) NOT NULL,
    email       VARCHAR(150) NOT NULL UNIQUE,
    created_at  DATE NOT NULL DEFAULT CURRENT_DATE
);

-- 2. Справочник типов тренировок
CREATE TABLE workout_types (
    type_id  SERIAL PRIMARY KEY,
    name     VARCHAR(50) NOT NULL UNIQUE
);

-- 3. Беговая обувь (принадлежит пользователю)
CREATE TABLE shoes (
    shoe_id        SERIAL PRIMARY KEY,
    user_id        INT NOT NULL REFERENCES users(user_id) ON DELETE CASCADE,
    brand          VARCHAR(60) NOT NULL,
    model          VARCHAR(80) NOT NULL,
    purchase_date  DATE,
    max_km         NUMERIC(6,1) NOT NULL DEFAULT 800 CHECK (max_km > 0)
);

-- 4. Тренировки (принадлежит пользователю, имеет тип)
CREATE TABLE workouts (
    workout_id    SERIAL PRIMARY KEY,
    user_id       INT NOT NULL REFERENCES users(user_id) ON DELETE CASCADE,
    type_id       INT NOT NULL REFERENCES workout_types(type_id),
    workout_date  DATE NOT NULL,
    distance_km   NUMERIC(6,2) NOT NULL CHECK (distance_km > 0),
    duration_min  INT NOT NULL CHECK (duration_min > 0),
    notes         TEXT
);

-- 5. Связь "тренировка - пара обуви" (M:N: в одной тренировке может быть одна пара,
--    одна пара может использоваться во многих тренировках)
CREATE TABLE workout_shoes (
    workout_id  INT NOT NULL REFERENCES workouts(workout_id) ON DELETE CASCADE,
    shoe_id     INT NOT NULL REFERENCES shoes(shoe_id) ON DELETE CASCADE,
    PRIMARY KEY (workout_id, shoe_id)
);

CREATE INDEX idx_workouts_user_date ON workouts(user_id, workout_date);
CREATE INDEX idx_shoes_user ON shoes(user_id);
