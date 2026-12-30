-- =============================================================
-- Pedal Point - View and Verification Queries (R7: D2-D4)
-- Run order: 1. schema.sql  2. queries.sql  3. programs.sql
-- =============================================================

USE rental_db;

-- -------------------------------------------------------------
-- View: rental_details (joins customers, items, and rentals)
-- -------------------------------------------------------------
DROP VIEW IF EXISTS rental_details;

CREATE VIEW rental_details AS
SELECT
    r.rental_id,
    r.customer_id,
    c.name AS customer,
    i.item_name AS item,
    i.item_type AS type,
    r.start_date,
    r.days,
    r.amount
FROM rentals r
INNER JOIN customers c ON r.customer_id = c.customer_id
INNER JOIN items i     ON r.item_code   = i.item_code;

-- -------------------------------------------------------------
-- D2: View rental_details for customer 2 (Bela), newest first
-- Expected: Rentals 7, 3, 2; total Rs. 1600.00
-- -------------------------------------------------------------
SELECT
    rental_id,
    customer,
    item,
    type,
    start_date,
    days,
    amount
FROM rental_details
WHERE customer_id = 2
ORDER BY start_date DESC, rental_id DESC;

SELECT
    customer,
    COUNT(*) AS rental_count,
    SUM(amount) AS total_amount
FROM rental_details
WHERE customer_id = 2
GROUP BY customer;

-- -------------------------------------------------------------
-- D3: Rentals above the average amount (subquery)
-- Expected: Average Rs. 425.00; rentals 2, 4, 5, 7
-- -------------------------------------------------------------
SELECT ROUND(AVG(amount), 2) AS average_rental_amount
FROM rentals;

SELECT
    r.rental_id,
    c.name AS customer,
    i.item_name AS item,
    r.start_date,
    r.days,
    r.amount
FROM rentals r
INNER JOIN customers c ON r.customer_id = c.customer_id
INNER JOIN items i     ON r.item_code   = i.item_code
WHERE r.amount > (SELECT AVG(amount) FROM rentals)
ORDER BY r.rental_id;

-- -------------------------------------------------------------
-- D4: Customers with no rentals (LEFT JOIN)
-- Expected: Disha only
-- -------------------------------------------------------------
SELECT
    c.customer_id,
    c.name,
    c.city
FROM customers c
LEFT JOIN rentals r ON c.customer_id = r.customer_id
WHERE r.rental_id IS NULL;
