# Mini-Mart-Inventory-Point-of-Sale-POS-System

A console-based Inventory Management and Point-of-Sale (POS) application written in C. It manages up to 100 products, processes customer transactions with tiered discounts, and generates real-time store analytics.

## Features

- **Add Product:** Register new items with a unique code, name, category, price, and stock quantity.
- **View Inventory:** Display all products currently in stock with their details.
- **Process Sale (POS):**
  - Add multiple items to a customer's cart by product code.
  - Automatically validates available stock and deducts purchased quantities.
  - Applies automatic tiered discounts:
    - **5% off** for subtotals ≥ $20
    - **10% off** for subtotals ≥ $50
    - **15% off** for subtotals ≥ $100
  - Prints an itemized customer receipt and updates total daily revenue.
- **Store Analytics:**
  - Calculates total inventory value (`price × stock`).
  - Tracks total daily revenue.
  - Identifies the highest-priced product.
  - Displays low-stock alerts for items with fewer than 5 units remaining.
- **Search Product:** Look up a specific product by its numeric code.
- **Sort by Price:** Sort and display the inventory from lowest to highest price.

## Getting Started

### Prerequisites
- A C compiler (e.g., `gcc`, `clang`, or MinGW on Windows)

### Compile & Run
```bash
gcc main.c -o minimart
./minimart
