-- =============================================================
-- Pedal Point - MySQL 8 Database Schema & Seed Data (R6)
-- Run order: 1. schema.sql  2. queries.sql  3. programs.sql
-- Safe to run multiple times without errors.
-- =============================================================

DROP DATABASE IF EXISTS rental_db;
CREATE DATABASE rental_db
    CHARACTER SET utf8mb4
    COLLATE utf8mb4_unicode_ci;

USE rental_db;

-- -------------------------------------------------------------
-- Table 1: customers
-- -------------------------------------------------------------
CREATE TABLE customers (
    customer_id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    city VARCHAR(100) NOT NULL
) ENGINE=InnoDB;

-- -------------------------------------------------------------
-- Table 2: items (6 bicycles across 3 categories)
-- -------------------------------------------------------------
CREATE TABLE items (
    item_code INT AUTO_INCREMENT PRIMARY KEY,
    item_name VARCHAR(100) NOT NULL,
    item_type VARCHAR(30) NOT NULL,
    daily_rate DECIMAL(10, 2) NOT NULL,
    deposit DECIMAL(10, 2) NOT NULL,
    max_days INT NOT NULL,
    late_fee_per_day DECIMAL(10, 2) NOT NULL,
    available BOOLEAN NOT NULL DEFAULT TRUE,
    CHECK (daily_rate > 0),
    CHECK (deposit > 0),
    CHECK (max_days > 0),
    CHECK (late_fee_per_day > 0)
) ENGINE=InnoDB;

-- -------------------------------------------------------------
-- Table 3: rentals
-- -------------------------------------------------------------
CREATE TABLE rentals (
    rental_id INT AUTO_INCREMENT PRIMARY KEY,
    customer_id INT NOT NULL,
    item_code INT NOT NULL,
    start_date DATE NOT NULL,
    days INT NOT NULL,
    amount DECIMAL(10, 2) NOT NULL,
    CHECK (days > 0),
    CHECK (amount >= 0),
    CONSTRAINT fk_rentals_customer
        FOREIGN KEY (customer_id) REFERENCES customers(customer_id)
        ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_rentals_item
        FOREIGN KEY (item_code) REFERENCES items(item_code)
        ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE=InnoDB;

-- -------------------------------------------------------------
-- Seed Data: 4 Customers (exact PDF page 3 data)
-- -------------------------------------------------------------
INSERT INTO customers (customer_id, name, city) VALUES
    (1, 'Aman',   'Ahmedabad'),
    (2, 'Bela',   'Surat'),
    (3, 'Chirag', 'Vadodara'),
    (4, 'Disha',  'Rajkot');

-- -------------------------------------------------------------
-- Seed Data: 6 Bikes (all start available = TRUE)
-- -------------------------------------------------------------
INSERT INTO items (item_code, item_name, item_type, daily_rate, deposit, max_days, late_fee_per_day, available) VALUES
    (101, 'Roadster', 'City bike',   150.00,  500.00,  7, 300.00, TRUE),
    (102, 'Breeze',   'City bike',   150.00,  500.00,  7, 300.00, TRUE),
    (103, 'Ridge',    'Geared bike', 250.00, 1000.00, 10, 400.00, TRUE),
    (104, 'Trail',    'Geared bike', 250.00, 1000.00, 10, 400.00, TRUE),
    (105, 'Sparky',   'Kids bike',   100.00,  300.00,  7, 150.00, TRUE),
    (106, 'Tiny',     'Kids bike',   100.00,  300.00,  7, 150.00, TRUE);

-- -------------------------------------------------------------
-- Seed Data: 8 Rentals (exact PDF page 3 data)
-- -------------------------------------------------------------
INSERT INTO rentals (rental_id, customer_id, item_code, start_date, days, amount) VALUES
    (1, 1, 101, '2026-06-05', 2, 300.00),
    (2, 2, 103, '2026-06-12', 3, 750.00),
    (3, 2, 105, '2026-06-20', 1, 100.00),
    (4, 3, 102, '2026-06-28', 4, 600.00),
    (5, 1, 104, '2026-07-02', 2, 500.00),
    (6, 3, 106, '2026-07-08', 3, 200.00),
    (7, 2, 101, '2026-07-15', 5, 750.00),
    (8, 1, 105, '2026-07-22', 2, 200.00);
