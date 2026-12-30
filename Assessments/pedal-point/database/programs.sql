-- =============================================================
-- Pedal Point - Stored Procedures & Trigger (R8: D1 & D5)
-- Run order: 1. schema.sql  2. queries.sql  3. programs.sql
-- =============================================================

USE rental_db;

DROP TRIGGER IF EXISTS after_rental_insert;
DROP PROCEDURE IF EXISTS monthly_summary;
DROP PROCEDURE IF EXISTS new_rental;

DELIMITER //

-- -------------------------------------------------------------
-- Trigger: after_rental_insert
-- Automatically marks the rented bike unavailable after INSERT.
-- -------------------------------------------------------------
CREATE TRIGGER after_rental_insert
AFTER INSERT ON rentals
FOR EACH ROW
BEGIN
    UPDATE items
    SET available = FALSE
    WHERE item_code = NEW.item_code;
END //

-- -------------------------------------------------------------
-- Stored Procedure: monthly_summary(p_month, p_year)
-- Test D1: CALL monthly_summary(7, 2026);
-- Expected:
--   City bike:   1 rental,  Rs.  750.00
--   Geared bike: 1 rental,  Rs.  500.00
--   Kids bike:   2 rentals, Rs.  400.00
--   TOTAL:       4 rentals, Rs. 1650.00
-- -------------------------------------------------------------
CREATE PROCEDURE monthly_summary(
    IN p_month INT,
    IN p_year  INT
)
BEGIN
    SELECT
        COALESCE(i.item_type, 'TOTAL') AS bike_type,
        COUNT(r.rental_id)             AS rental_count,
        COALESCE(SUM(r.amount), 0.00)  AS total_amount
    FROM rentals r
    INNER JOIN items i ON r.item_code = i.item_code
    WHERE MONTH(r.start_date) = p_month
      AND YEAR(r.start_date)  = p_year
    GROUP BY i.item_type WITH ROLLUP;
END //

-- -------------------------------------------------------------
-- Stored Procedure: new_rental(customer, item, date, days, amount)
-- Uses a transaction to safely insert only if the item is available.
-- If unavailable, outputs 'Item not available' and rolls back.
-- Test D5:
--   CALL new_rental(4, 102, '2026-07-25', 2, 300.00);  -- 1st: adds rental 9, item 102 -> unavailable
--   CALL new_rental(4, 102, '2026-07-25', 2, 300.00);  -- 2nd: prints 'Item not available', still 9 rentals
-- -------------------------------------------------------------
CREATE PROCEDURE new_rental(
    IN p_customer_id INT,
    IN p_item_code   INT,
    IN p_start_date  DATE,
    IN p_days        INT,
    IN p_amount      DECIMAL(10, 2)
)
BEGIN
    DECLARE v_available BOOLEAN DEFAULT NULL;
    DECLARE v_new_rental_id INT DEFAULT NULL;

    DECLARE EXIT HANDLER FOR SQLEXCEPTION
    BEGIN
        ROLLBACK;
        SELECT 'Transaction rolled back due to an error' AS message;
    END;

    START TRANSACTION;

    SELECT available
      INTO v_available
      FROM items
     WHERE item_code = p_item_code
       FOR UPDATE;

    IF v_available IS NULL THEN
        ROLLBACK;
        SELECT 'Item not available' AS message;
    ELSEIF v_available = TRUE THEN
        INSERT INTO rentals (customer_id, item_code, start_date, days, amount)
        VALUES (p_customer_id, p_item_code, p_start_date, p_days, p_amount);

        SET v_new_rental_id = LAST_INSERT_ID();
        -- Note: trigger after_rental_insert marks items.available = FALSE

        COMMIT;
        SELECT
            CONCAT('Rental ', v_new_rental_id, ' added successfully') AS message,
            v_new_rental_id AS rental_id;
    ELSE
        ROLLBACK;
        SELECT 'Item not available' AS message;
    END IF;
END //

DELIMITER ;

-- =============================================================
-- Verification Commands (run individually in MySQL Workbench):
-- =============================================================
-- D1:
--   CALL monthly_summary(7, 2026);
--
-- D5:
--   CALL new_rental(4, 102, '2026-07-25', 2, 300.00);
--   CALL new_rental(4, 102, '2026-07-25', 2, 300.00);
--   SELECT item_code, item_name, available FROM items WHERE item_code = 102;
--   SELECT COUNT(*) AS total_rentals FROM rentals;
