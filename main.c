/* Supermarket Billing System using Structures and Files (single-file version)
   Features: inventory in a binary file, billing with GST/discount,
   bills saved to a text file, sales history. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ================= STRUCTURES, CONSTANTS, PROTOTYPES ================= */

#define NAME_LEN        30
#define MAX_PRODUCTS    200
#define MAX_BILL_ITEMS  50
#define LOW_STOCK       5

#define PRODUCT_FILE    "products.dat"   /* binary file: inventory            */
#define BILL_FILE       "bills.txt"      /* text file: every bill printed     */
#define COUNTER_FILE    "billno.txt"     /* text file: last bill number used  */

#define GST_RATE        5.0f             /* % tax added on every bill         */
#define DISCOUNT_LIMIT  2000.0f          /* subtotal needed for a discount    */
#define DISCOUNT_RATE   10.0f            /* % discount on large bills         */

/* One item in the store's inventory (saved to PRODUCT_FILE). */
struct Product {
    int   id;
    char  name[NAME_LEN];
    float price;
    int   stock;
};

/* One line on a customer's bill. */
struct BillItem {
    int   id;
    char  name[NAME_LEN];
    float price;
    int   qty;
    float amount;
};

/* utils.c - safe keyboard input */
void  readLine(const char *prompt, char *buf, int size);
int   readInt(const char *prompt, int min, int max);
float readFloat(const char *prompt, float min, float max);

/* product.c - inventory management */
int  loadProducts(struct Product list[]);
int  saveProducts(struct Product list[], int count);
int  findProduct(struct Product list[], int count, int id);
void loadSampleData(void);
void viewProducts(void);
void addProduct(void);
void updateProduct(void);
void deleteProduct(void);

/* billing.c - bill creation and sales history */
void createBill(void);
void viewSalesHistory(void);

/* ================= INPUT HELPERS ================= */
/* utils.c - input helpers. Every read uses fgets + strtol/strtod so that
   wrong input (letters, blanks, out-of-range numbers) never crashes the program. */

/* Prints a prompt and reads one line, removing the trailing newline. */
void readLine(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {      /* end of input: stop cleanly */
        printf("\nInput ended. Exiting.\n");
        exit(0);
    }
    buf[strcspn(buf, "\n")] = '\0';
}

/* Keeps asking until the user types a whole number between min and max. */
int readInt(const char *prompt, int min, int max) {
    char line[64], *end;
    long v;
    while (1) {
        readLine(prompt, line, sizeof line);
        v = strtol(line, &end, 10);
        if (end != line && *end == '\0' && v >= min && v <= max)
            return (int)v;
        printf("Invalid input. Enter a whole number from %d to %d.\n", min, max);
    }
}

/* Keeps asking until the user types a number between min and max. */
float readFloat(const char *prompt, float min, float max) {
    char line[64], *end;
    double v;
    while (1) {
        readLine(prompt, line, sizeof line);
        v = strtod(line, &end);
        if (end != line && *end == '\0' && v >= min && v <= max)
            return (float)v;
        printf("Invalid input. Enter a number from %.2f to %.2f.\n", min, max);
    }
}

/* ================= INVENTORY ================= */
/* product.c - inventory operations. The inventory is kept in a binary file
   (PRODUCT_FILE) as an array of struct Product written with fwrite/fread. */

/* Reads all products from the file into list[]; returns how many were read. */
int loadProducts(struct Product list[]) {
    FILE *fp = fopen(PRODUCT_FILE, "rb");
    if (fp == NULL) return 0;                   /* no file yet = empty store */
    int count = (int)fread(list, sizeof(struct Product), MAX_PRODUCTS, fp);
    fclose(fp);
    return count;
}

/* Overwrites the file with the first count products of list[]. */
int saveProducts(struct Product list[], int count) {
    FILE *fp = fopen(PRODUCT_FILE, "wb");
    if (fp == NULL) {
        printf("Error: cannot write to %s\n", PRODUCT_FILE);
        return 0;
    }
    fwrite(list, sizeof(struct Product), count, fp);
    fclose(fp);
    return 1;
}

/* Linear search by product ID; returns the index or -1 if not found. */
int findProduct(struct Product list[], int count, int id) {
    for (int i = 0; i < count; i++)
        if (list[i].id == id) return i;
    return -1;
}

/* Fills the inventory with ten demo items (used for the first run/demo). */
void loadSampleData(void) {
    struct Product sample[] = {
        {101, "Basmati Rice 1kg",   95.00f, 50},
        {102, "Sugar 1kg",          44.50f, 60},
        {103, "Toor Dal 1kg",      140.00f, 40},
        {104, "Sunflower Oil 1L",  135.00f, 30},
        {105, "Milk 500ml",         28.00f, 80},
        {106, "Wheat Flour 5kg",   230.00f, 25},
        {107, "Tea Powder 250g",   120.00f, 35},
        {108, "Bath Soap",          38.00f, 100},
        {109, "Toothpaste 150g",    89.00f, 45},
        {110, "Notebook A4",        60.00f, 3}
    };
    int n = (int)(sizeof(sample) / sizeof(sample[0]));
    if (saveProducts(sample, n))
        printf("Loaded %d sample products.\n", n);
}

/* Prints the inventory as a table and flags items that are running low. */
void viewProducts(void) {
    struct Product list[MAX_PRODUCTS];
    int count = loadProducts(list);
    if (count == 0) {
        printf("\nNo products in inventory.\n");
        return;
    }
    printf("\n%-6s %-30s %10s %7s\n", "ID", "Name", "Price", "Stock");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < count; i++)
        printf("%-6d %-30s %10.2f %7d%s\n", list[i].id, list[i].name,
               list[i].price, list[i].stock,
               list[i].stock < LOW_STOCK ? "  (low)" : "");
}

/* Adds a new product after checking the ID is unused. */
void addProduct(void) {
    struct Product list[MAX_PRODUCTS];
    int count = loadProducts(list);
    if (count >= MAX_PRODUCTS) {
        printf("Inventory is full.\n");
        return;
    }
    struct Product *p = &list[count];           /* slot for the new product */
    p->id = readInt("Product ID (1-999999): ", 1, 999999);
    if (findProduct(list, count, p->id) != -1) {
        printf("A product with ID %d already exists.\n", p->id);
        return;
    }
    readLine("Product name: ", p->name, NAME_LEN);
    if (p->name[0] == '\0') {
        printf("Name cannot be empty.\n");
        return;
    }
    p->price = readFloat("Price: ", 0.01f, 1000000.0f);
    p->stock = readInt("Stock quantity: ", 0, 1000000);
    if (saveProducts(list, count + 1))
        printf("Product added.\n");
}

/* Changes the price of a product or adds new stock to it. */
void updateProduct(void) {
    struct Product list[MAX_PRODUCTS];
    int count = loadProducts(list);
    int id = readInt("Product ID to update: ", 1, 999999);
    int idx = findProduct(list, count, id);
    if (idx == -1) {
        printf("Product not found.\n");
        return;
    }
    struct Product *p = &list[idx];
    printf("Selected: %s (price %.2f, stock %d)\n", p->name, p->price, p->stock);
    int choice = readInt("1. Change price   2. Add stock : ", 1, 2);
    if (choice == 1)
        p->price = readFloat("New price: ", 0.01f, 1000000.0f);
    else
        p->stock += readInt("Quantity to add: ", 1, 1000000);
    if (saveProducts(list, count))
        printf("Product updated.\n");
}

/* Removes a product by shifting the later entries one place to the left. */
void deleteProduct(void) {
    struct Product list[MAX_PRODUCTS];
    int count = loadProducts(list);
    int id = readInt("Product ID to delete: ", 1, 999999);
    int idx = findProduct(list, count, id);
    if (idx == -1) {
        printf("Product not found.\n");
        return;
    }
    if (readInt("Confirm delete? (1 = yes, 0 = no): ", 0, 1) == 0) {
        printf("Cancelled.\n");
        return;
    }
    for (struct Product *p = &list[idx]; p < &list[count - 1]; p++)
        *p = *(p + 1);                          /* shift left over the gap */
    count--;
    if (saveProducts(list, count))
        printf("Product deleted.\n");
}

/* ================= BILLING ================= */
/* billing.c - builds a customer bill, updates stock, and records every bill
   in a text file so the sales history can be shown later. */

/* Reads the last bill number from COUNTER_FILE, adds 1, saves and returns it. */
static int nextBillNo(void) {
    int no = 0;
    FILE *fp = fopen(COUNTER_FILE, "r");
    if (fp != NULL) {
        if (fscanf(fp, "%d", &no) != 1) no = 0;
        fclose(fp);
    }
    no++;
    fp = fopen(COUNTER_FILE, "w");
    if (fp != NULL) {
        fprintf(fp, "%d\n", no);
        fclose(fp);
    }
    return no;
}

/* Works out subtotal, discount, GST and grand total (results via pointers). */
static void computeTotals(struct BillItem items[], int n,
                          float *sub, float *disc, float *gst, float *total) {
    *sub = 0;
    for (int i = 0; i < n; i++)
        *sub += items[i].amount;
    *disc  = (*sub >= DISCOUNT_LIMIT) ? *sub * DISCOUNT_RATE / 100.0f : 0.0f;
    *gst   = (*sub - *disc) * GST_RATE / 100.0f;
    *total = *sub - *disc + *gst;
}

/* Prints the receipt to any stream: stdout for the screen, a file for history. */
static void printReceipt(FILE *out, int billNo, const char *cust,
                         struct BillItem items[], int n,
                         float sub, float disc, float gst, float total) {
    char when[32];
    time_t now = time(NULL);
    strftime(when, sizeof when, "%d-%m-%Y %H:%M", localtime(&now));

    fprintf(out, "\n=======================================================\n");
    fprintf(out, "                    SUPERMARKET BILL\n");
    fprintf(out, "=======================================================\n");
    fprintf(out, "Bill No : %d\nDate    : %s\nCustomer: %s\n", billNo, when, cust);
    fprintf(out, "-------------------------------------------------------\n");
    fprintf(out, "%-6s %-22s %8s %5s %10s\n", "ID", "Item", "Price", "Qty", "Amount");
    fprintf(out, "-------------------------------------------------------\n");
    for (int i = 0; i < n; i++)
        fprintf(out, "%-6d %-22.22s %8.2f %5d %10.2f\n", items[i].id,
                items[i].name, items[i].price, items[i].qty, items[i].amount);
    fprintf(out, "-------------------------------------------------------\n");
    char label[48];
    fprintf(out, "%-37s %17.2f\n", "Subtotal", sub);
    if (disc > 0) {
        snprintf(label, sizeof label, "Discount (%.0f%% on %.0f or more)",
                 DISCOUNT_RATE, DISCOUNT_LIMIT);
        fprintf(out, "%-37s %17.2f\n", label, -disc);
    }
    snprintf(label, sizeof label, "GST (%.0f%%)", GST_RATE);
    fprintf(out, "%-37s %17.2f\n", label, gst);
    fprintf(out, "%-37s %17.2f\n", "GRAND TOTAL", total);
    fprintf(out, "=======================================================\n");
    fprintf(out, "              Thank you! Visit again.\n");
}

/* Main billing flow: pick products, check stock, print and store the bill. */
void createBill(void) {
    struct Product  list[MAX_PRODUCTS];
    struct BillItem items[MAX_BILL_ITEMS];
    int count = loadProducts(list);
    int n = 0;

    if (count == 0) {
        printf("\nNo products available. Add products first.\n");
        return;
    }
    char cust[NAME_LEN];
    readLine("\nCustomer name (Enter for walk-in): ", cust, sizeof cust);
    if (cust[0] == '\0') strcpy(cust, "Walk-in");
    viewProducts();

    while (n < MAX_BILL_ITEMS) {
        int id = readInt("\nEnter product ID (0 to finish): ", 0, 999999);
        if (id == 0) break;

        int idx = findProduct(list, count, id);
        if (idx == -1) {
            printf("Product not found.\n");
            continue;
        }
        struct Product *p = &list[idx];
        if (p->stock == 0) {
            printf("%s is out of stock.\n", p->name);
            continue;
        }
        int qty = readInt("Quantity: ", 1, 1000000);
        if (qty > p->stock) {
            printf("Only %d of %s left in stock.\n", p->stock, p->name);
            continue;
        }

        /* if this product is already on the bill, just increase its quantity */
        int k;
        for (k = 0; k < n; k++)
            if (items[k].id == id) break;
        if (k == n) {
            items[n].id = p->id;
            strcpy(items[n].name, p->name);
            items[n].price = p->price;
            items[n].qty = qty;
            items[n].amount = p->price * qty;
            n++;
        } else {
            items[k].qty += qty;
            items[k].amount = items[k].price * items[k].qty;
        }
        p->stock -= qty;                        /* reduce stock in memory */
        printf("Added %d x %s\n", qty, p->name);
    }

    if (n == 0) {
        printf("No items added. Bill cancelled.\n");
        return;                                 /* stock was never saved */
    }

    float sub, disc, gst, total;
    computeTotals(items, n, &sub, &disc, &gst, &total);
    int billNo = nextBillNo();

    printReceipt(stdout, billNo, cust, items, n, sub, disc, gst, total);

    FILE *fp = fopen(BILL_FILE, "a");           /* append to the history */
    if (fp != NULL) {
        printReceipt(fp, billNo, cust, items, n, sub, disc, gst, total);
        fclose(fp);
    } else {
        printf("Warning: could not save the bill to %s\n", BILL_FILE);
    }
    saveProducts(list, count);                  /* now make stock changes permanent */
}

/* Shows every bill saved so far by copying the history file to the screen. */
void viewSalesHistory(void) {
    char line[128];
    FILE *fp = fopen(BILL_FILE, "r");
    if (fp == NULL) {
        printf("\nNo bills have been generated yet.\n");
        return;
    }
    while (fgets(line, sizeof line, fp) != NULL)
        fputs(line, stdout);
    fclose(fp);
}

/* ================= MAIN ================= */
/* main.c - Supermarket Billing System (Structures and Files).
   Shows the menu and calls the module functions. */

static void showMenu(void) {
    printf("\n========== SUPERMARKET BILLING SYSTEM ==========\n");
    printf(" 1. Create a bill\n");
    printf(" 2. View products\n");
    printf(" 3. Add a product\n");
    printf(" 4. Update a product (price / stock)\n");
    printf(" 5. Delete a product\n");
    printf(" 6. View sales history\n");
    printf(" 0. Exit\n");
    printf("================================================\n");
}

int main(void) {
    struct Product tmp[MAX_PRODUCTS];
    int choice;

    /* first run: offer demo data so the program can be tried straight away */
    if (loadProducts(tmp) == 0) {
        printf("No inventory found.\n");
        if (readInt("Load 10 sample products? (1 = yes, 0 = no): ", 0, 1))
            loadSampleData();
    }

    do {
        showMenu();
        choice = readInt("Enter your choice: ", 0, 6);
        switch (choice) {
            case 1: createBill();        break;
            case 2: viewProducts();      break;
            case 3: addProduct();        break;
            case 4: updateProduct();     break;
            case 5: deleteProduct();     break;
            case 6: viewSalesHistory();  break;
            case 0: printf("Goodbye!\n"); break;
        }
    } while (choice != 0);
    return 0;
}
