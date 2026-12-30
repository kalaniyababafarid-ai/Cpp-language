# Pedal Point — Bicycle Rental Management System

**Live Project Page (GitHub Pages):** `https://YOUR-USERNAME.github.io/pedal-point/` *(update `YOUR-USERNAME` after publishing)*  
**GitHub Repository:** `https://github.com/YOUR-USERNAME/pedal-point` *(update `YOUR-USERNAME` after pushing)*  
**Assessment:** TOPS Technologies — Software Engineering Case Study **M5-A1**

![Pedal Point Project Page](screenshots/project-page-desktop.png)

---

## 1. Project Introduction & Client Problem

**Mr. Kunal Vyas** operates **Pedal Point**, a bicycle rental counter near the **Sabarmati Riverfront, Ahmedabad**, offering City Bikes, Geared Bikes, and Kids' Bikes by the day.

Previously, rentals were tracked in a manual paper register:
- The **10% long-rental discount** on geared bikes (5+ days) and the **every 3rd day free** rule on kids' bikes were applied by guesswork.
- **Late returns** were not consistently calculated or deducted from deposits.
- At month end, nobody could tell **which bike category earned the most revenue**.

> *"Each kind of bike is priced differently. I need a counter program that gets every bill and deposit right, and records I can ask questions of at the end of the month."* — Mr. Kunal Vyas

**Pedal Point** solves this with:
1. **Planning Diagrams (M1):** Kanban board (8 user stories), UML Class Diagram, and ER Diagram.
2. **Counter Billing Program (M4):** Clean OOP C++17 console application with `fstream` persistence.
3. **Database & Reporting Layer (M5):** MySQL 8 schema, view, subquery & `LEFT JOIN` reports, stored procedures, transaction rollback protection, and an `AFTER INSERT` trigger.
4. **Live Showcase Page (M2):** Responsive Bootstrap 5 website tested across `360px`, `768px`, and `1200px` viewports.

---

## 2. Business Rules

| Type | Bikes | Rate / Day | Deposit | Max Days | Pricing Rule | Late Fee |
| :--- | :--- | :---: | :---: | :---: | :--- | :---: |
| **1 · City Bike** | `101 Roadster`, `102 Breeze` | Rs. 150 | Rs. 500 | 7 | Standard daily rate | Rs. 300 / extra day |
| **2 · Geared Bike** | `103 Ridge`, `104 Trail` | Rs. 250 | Rs. 1,000 | 10 | **10% off** for 5+ days | Rs. 400 / extra day |
| **3 · Kids Bike** | `105 Sparky`, `106 Tiny` | Rs. 100 | Rs. 300 | 7 | **Every 3rd day FREE** | Rs. 150 / extra day |

---

## 3. Technologies Used

- **C++17** (`g++ -Wall -Wextra`), Object-Oriented Programming, `fstream` file persistence
- **MySQL 8 / MySQL Workbench** (`InnoDB`, Views, Subqueries, `LEFT JOIN`, Stored Procedures, Transactions, Triggers)
- **HTML5, CSS3, JavaScript (ES6), Bootstrap 5.3 & Bootstrap Icons**
- **Git & GitHub Pages** for version control and live hosting

---

## 4. Key Features

### C++ Counter Program (`program/rentals.cpp`)
- Abstract base class `Bike` with private members (`code`, `name`, `rate`, `deposit`, `available`), constructor, getters, setters (reject values `<= 0`), pure virtual `charge(days)`, and virtual `show()`.
- Derived classes `CityBike`, `GearedBike`, and `KidsBike` overriding `charge(days)` and stored in a polymorphic `Bike* items[6]` array.
- Complete 6-option menu:
  1. List Items
  2. New Rental (prints full receipt with ID, customer, phone, bike, days, charge, deposit, pay now)
  3. Return Item (calculates late fee, deposit refund, and marks bike available again)
  4. Search By Type (1–3)
  5. Rental Report (all rentals, items out of 6, total charges, total late fees, next rental ID)
  6. Save & Exit (`items.txt` and `rentals.txt`)
- Input validation: codes `101–106`, max days `7/10/7`, type `1–3`, menu `1–6`, and 10-digit phone numbers.
- Persistent state & automatic **Rental ID continuation** after restarting.

### MySQL 8 Database (`database/`)
- **`schema.sql`**: Safely drops/recreates `rental_db` with `customers`, `items`, and `rentals` (PK/FK, `NOT NULL`, `DECIMAL(10,2)`, `AUTO_INCREMENT`), 6 bikes, and exact seed data from PDF page 3. Safe to run twice.
- **`queries.sql`**: Creates view `rental_details` (joining all 3 tables) and executes checks **D2–D4**.
- **`programs.sql`**: Creates `monthly_summary(month, year)` (`GROUP BY ... WITH ROLLUP`), transactional `new_rental(customer, item, date, days, amount)` (locks row, inserts only when available, otherwise prints `Item not available` and rolls back), and trigger `after_rental_insert` (marks rented bike unavailable).

### Responsive Website (`index.html`, `style.css`, `script.js`)
- Blue, white, and green Pedal Point theme with Bootstrap 5.
- Interactive **Bill & Refund Estimator** mirroring exact C++ formulas (with T1, T2+T6, T3 quick presets).
- Zoomable modal previews for all planning diagrams and authentic C++ test screenshots.

---

## 5. Folder Structure

```text
pedal-point/
├── index.html
├── README.md
├── style.css
├── script.js
├── program/
│   ├── rentals.cpp
│   ├── items.txt
│   └── rentals.txt
├── database/
│   ├── schema.sql
│   ├── queries.sql
│   └── programs.sql
├── planning/
│   ├── kanban-board.png
│   ├── class-diagram.png
│   └── er-diagram.png
└── screenshots/
    ├── project-page-desktop.png
    ├── program-tests/
    │   ├── t1-t3-new-rentals.png
    │   ├── t4-t6-validation-return.png
    │   └── t7-t8-search-report-restart.png
    └── database-tests/
        └── HOW_TO_CAPTURE.md
```

---

## 6. How to Run the C++ Program

```bash
cd program
g++ -Wall -Wextra -std=c++17 rentals.cpp -o rentals
./rentals          # Linux / macOS
.\rentals.exe      # Windows PowerShell / CMD
```

To re-run tests **T1–T8** from a clean state, delete `items.txt` and `rentals.txt` inside `program/` before starting the executable.

---

## 7. How to Run the MySQL 8 SQL Files (Exact Order)

Open MySQL Workbench (or `mysql` CLI) connected to your local MySQL 8 server and run in **this exact order**:

1. `database/schema.sql` *(creates `rental_db`, tables, 6 bikes, and seed data — run twice to verify idempotency)*
2. `database/queries.sql` *(creates view `rental_details` and runs D2–D4 queries)*
3. `database/programs.sql` *(creates trigger `after_rental_insert`, `monthly_summary`, and `new_rental`)*

Then run the verification calls for **D1** and **D5**:
```sql
CALL monthly_summary(7, 2026);
CALL new_rental(4, 102, '2026-07-25', 2, 300.00);  -- 1st call: adds rental 9, marks 102 unavailable
CALL new_rental(4, 102, '2026-07-25', 2, 300.00);  -- 2nd call: prints 'Item not available', rolls back
```

---

## 8. Test Results

### C++ Program Tests (T1–T8) — Verified (`g++ -Wall -Wextra`, 0 Warnings)

| Test | Input | Expected | Actual Output | Status |
| :--- | :--- | :--- | :--- | :---: |
| **T1** | Option 2: `101`, `3`, `Aman`, `9876543210` | Charge Rs. 450, pay Rs. 950 | Rental 1: Rs. 450.00, Pay Now Rs. 950.00 | **PASS** |
| **T2** | Option 2: `103`, `5`, `Bela`, `9876543210` | Charge Rs. 1125, pay Rs. 2125 | Rental 2: Base Rs. 1250 (-10%) = Rs. 1125.00, Pay Now Rs. 2125.00 | **PASS** |
| **T3** | Option 2: `105`, `3`, `Chirag`, `9876543210` | Charge Rs. 200, pay Rs. 500 | Rental 3: 1 free day = Rs. 200.00, Pay Now Rs. 500.00 | **PASS** |
| **T4** | Option 2: `101` again | Reject (already rented) | `Rejected. Item 101 is out on rental 1.` | **PASS** |
| **T5** | Option 2: `102`, `8` days | Reject (city max 7 days) | `Rejected. A city bike can be rented for at most 7 days.` | **PASS** |
| **T6** | Option 3: Rental `2`, `7` days | Late Rs. 800, refund Rs. 200 | Late Fee Rs. 800.00, Refund Rs. 200.00, 103 available | **PASS** |
| **T7** | Option 4: Type `2` | 103 & 104 available | `103 Ridge Available`, `104 Trail Available` | **PASS** |
| **T8** | Option 5 Report, Option 6, restart | 2/6 out, Rs. 1775, Rs. 800, ID 4 | Out 2 of 6, Charges Rs. 1775.00, Late Rs. 800.00, Next ID 4 persisted | **PASS** |

![T1–T3 New Rental Receipts](screenshots/program-tests/t1-t3-new-rentals.png)
![T4–T6 Rejections and Return](screenshots/program-tests/t4-t6-validation-return.png)
![T7–T8 Search, Report and Restart](screenshots/program-tests/t7-t8-search-report-restart.png)

### MySQL Database Tests (D1–D5) — Logic Cross-Checked; Workbench Capture Pending

> **Note:** MySQL 8 is not installed on the build machine used to create this project, so the exact relational queries and trigger logic were cross-checked mathematically in SQLite (`sqlite3`) against the seed data from `schema.sql`. Please run the `.sql` files in **MySQL 8 Workbench** to capture authentic screenshots into `screenshots/database-tests/` (see [`HOW_TO_CAPTURE.md`](screenshots/database-tests/HOW_TO_CAPTURE.md)).

| Test | Check | Expected / Verified Result | Status |
| :--- | :--- | :--- | :---: |
| **D1** | `CALL monthly_summary(7, 2026);` | City: 1 (Rs. 750.00) · Geared: 1 (Rs. 500.00) · Kids: 2 (Rs. 400.00) · **Total Rs. 1650.00** | SQL Ready (Logic Checked) |
| **D2** | `rental_details`, customer 2, newest first | Rentals **7, 3, 2** · **Total Rs. 1600.00** | SQL Ready (Logic Checked) |
| **D3** | Rentals above average (subquery) | Average **Rs. 425.00** · Rentals **2, 4, 5, 7** | SQL Ready (Logic Checked) |
| **D4** | Customers with no rentals (`LEFT JOIN`) | **Disha** only | SQL Ready (Logic Checked) |
| **D5** | `CALL new_rental(4, 102, '2026-07-25', 2, 300.00);` twice | 1st: adds rental **9**, trigger marks `102` unavailable. 2nd: `Item not available`, rolled back, still 9 rentals | SQL Ready (Logic Checked) |

---

## 9. Planning Diagrams

| Kanban Board (R1) | UML Class Diagram (R1 / R2) | ER Diagram (R1 / R6) |
| :---: | :---: | :---: |
| ![Kanban Board](planning/kanban-board.png) | ![Class Diagram](planning/class-diagram.png) | ![ER Diagram](planning/er-diagram.png) |

---

## 10. Publishing to GitHub & GitHub Pages

1. Create a **public** GitHub repository named `pedal-point`.
2. Replace `YOUR-USERNAME` in `README.md` and `index.html` with your actual GitHub username.
3. Run:
   ```bash
   cd pedal-point
   git init
   git add .
   git commit -m "Complete Pedal Point M5-A1 project"
   git branch -M main
   git remote add origin https://github.com/YOUR-USERNAME/pedal-point.git
   git push -u origin main
   ```
4. On GitHub, go to **Settings → Pages → Source: Deploy from a branch (`main` / `/root`) → Save**.
5. Copy the live URL and verify it on mobile and desktop before submitting to TOPS Technologies.

---

*Built for the TOPS Technologies Software Engineering Assessment (M5-A1) — 15-minute live walkthrough ready.*
