# How to Capture Real MySQL 8 Workbench Screenshots (D1–D5)

MySQL 8 / MySQL Workbench is not installed on the build machine where this repository was generated, so **no placeholder or fake Workbench screenshots** were placed here.

Once you open this folder on a machine with **MySQL 8** and **MySQL Workbench**:

1. Run the SQL scripts **in exact order**:
   - `database/schema.sql` (run twice to verify zero errors!)
   - `database/queries.sql` (creates `rental_details` view and executes D2–D4)
   - `database/programs.sql` (creates `monthly_summary`, `new_rental`, and `after_rental_insert` trigger)

2. Execute and screenshot each test result inside this folder:
   - `d1-monthly-summary.png` → `CALL monthly_summary(7, 2026);`
     - Expected: City bike 1 / 750.00, Geared bike 1 / 500.00, Kids bike 2 / 400.00, TOTAL 4 / 1650.00
   - `d2-rental-details-cust2.png` → `SELECT * FROM rental_details WHERE customer_id = 2 ORDER BY start_date DESC, rental_id DESC;` (plus `SUM(amount)` = `1600.00`)
     - Expected: Rentals 7, 3, 2; total Rs. 1600.00
   - `d3-above-average.png` → subquery from `queries.sql`
     - Expected: Average Rs. 425.00; rentals 2, 4, 5, 7
   - `d4-no-rentals-left-join.png` → `LEFT JOIN` query from `queries.sql`
     - Expected: Disha only
   - `d5-new-rental-transaction.png` → call `CALL new_rental(4, 102, '2026-07-25', 2, 300.00);` **twice**, then check `SELECT * FROM items WHERE item_code = 102;` and `SELECT COUNT(*) FROM rentals;`
     - Expected: 1st call adds rental 9 and trigger marks 102 unavailable (`0`); 2nd call prints `Item not available`, rolls back, still 9 rentals.
