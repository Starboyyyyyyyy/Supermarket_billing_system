SUPERMARKET BILLING SYSTEM

Using Structures and Files

1. PROJECT DESCRIPTION

The Supermarket Billing System is a menu-driven console application written in C. It automates the daily work of a small supermarket by managing product inventory, preparing customer bills, and maintaining a record of every sale.

The inventory is stored permanently in a binary file, and every bill is saved to a text file. Therefore, no data is lost when the program is closed.

The program is modular, with separate functions for input validation, inventory management, billing, and the main menu.

2. CONCEPTS USED

1. Structures: Product (ID, name, price, stock) and BillItem (one line on a bill).
2. File Handling: Binary files using fread() and fwrite() for inventory. Text files using fprintf() and fgets() for bills and bill counters.
3. Functions: Modular design with call by value and call by reference.
4. Pointers: Used in computeTotals, updateProduct, and for shifting records in deleteProduct.
5. Arrays: Arrays and arrays of structures hold the inventory and items on a bill.
6. Strings: strcpy(), strcspn(), and fgets() for names and safe input.
7. Control Statements: switch, if-else, for, while, and do-while.
8. Preprocessor Directives: #define constants for file names, GST rate, and discount rules.

3. FEATURES

- Add, view, update (price or stock), and delete products.
- Low-stock warning in the product list.
- Create a bill with any number of items for a customer.
- Stock availability check before an item is added to a bill.
- Repeated items are merged into a single bill line.
- Stock is reduced and saved only after the bill is completed.
- Automatic bill numbers and date/time on every bill.
- Sales history: View all previously generated bills.
- Input validation to prevent incorrect entries from crashing the program.
- Sample data option on the first run for quick testing.

4. BILL CALCULATION

The system calculates the following for every bill:

1. Item Amount = Price × Quantity
2. Subtotal = Sum of all item amounts.
3. Discount = 10% of the subtotal if the subtotal is ₹2,000 or more; otherwise, no discount.
4. GST = 5% of (Subtotal − Discount).
5. Grand Total = Subtotal − Discount + GST.

Example Calculation:

10 × Wheat Flour at ₹230.00 gives:

- Subtotal = ₹2,300.00
- Discount = ₹230.00
- GST = ₹103.50
- Grand Total = ₹2,173.50

The discount limit, discount rate, and GST rate can be changed in the #define lines at the top of the source file.

5. TECHNOLOGIES USED

- Programming Language: C (C99 or later)
- Compiler: GCC (MinGW on Windows)
- Editor: Visual Studio Code
- Version Control: Git and GitHub
- Storage:
  - Binary file: products.dat
  - Text file: bills.txt
  - Bill counter file: billno.txt

6. HOW TO RUN THE PROJECT

Step 1: Install a C compiler (GCC or MinGW) and make sure gcc --version works.

Step 2: Download or clone the repository.

Step 3: Open a terminal in the project folder.

Step 4: Compile the program using:

gcc -Wall -o billing supermarket_billing.c

Step 5: Run the program.

For Windows:
.\billing.exe

For Linux/macOS:
./billing

Step 6: On the first run, enter 1 to load the sample products. Then use the following menu:

1. Create a bill
2. View products
3. Add a product
4. Update a product (price / stock)
5. Delete a product
6. View sales history
7. Exit

The files products.dat, bills.txt, and billno.txt are created automatically in the same folder when the program runs.

7. SAMPLE OUTPUT

=======================================================
SUPERMARKET BILL

Bill No : 1
Customer: Asha

ID     Item                      Price   Qty     Amount

106    Wheat Flour 5kg          230.00    10    2300.00

Subtotal                                        2300.00
Discount (10% on 2000 or more)                  -230.00
GST (5%)                                         103.50
GRAND TOTAL                                     2173.50

8. TEAM MEMBERS

S.No.| Name| Register Number| Contribution
1| Prasanna M| 7376261EC339| Coding and implementation
2| S Praneshwaran| 7376261EC337| Ideology and functions
3| R G Gangkesh| 7376261EC347| GitHub and overview

TEAM NUMBER: 1

PROJECT TITLE: Supermarket Billing System Using Structures and Files

PROGRAMMING LANGUAGE: C

PROJECT TYPE: Menu-Driven Console Application# Supermarket_billing_system