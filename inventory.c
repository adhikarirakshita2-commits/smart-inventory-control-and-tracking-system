/* ==========================================================================
 * Smart Inventory Control and Tracking System
 * Data Structure Using C (23M15CA111) - MCA Project
 *
 * Data structures and algorithms used (as per the project synopsis):
 *   - Structure        : struct Product holds one product's complete record.
 *   - Singly Linked List: products are stored as nodes, each pointing to
 *                         the next, so products can be added/deleted
 *                         without shifting every other record.
 *   - Linear Search     : used to find a product by its ID, one node at a
 *                         time.
 *   - Bubble Sort        : used to arrange products by ID, quantity or
 *                         price, ascending or descending.
 *
 * Features implemented (menu driven):
 *   1. Add Product
 *   2. Display Products
 *   3. Search Product (by ID)
 *   4. Update Product (quantity and/or price)
 *   5. Delete Product
 *   6. Sort Products (by ID / Quantity / Price, Ascending / Descending)
 *   7. Low Stock Alert (quantity below a limit entered by the user)
 *   8. Total Inventory Value (sum of quantity * price over all products)
 *   9. Exit (frees every node before the program ends)
 * ========================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN     50
#define CATEGORY_LEN 30
#define LINE_LEN     256

/* ---------------------------- Data structure ---------------------------- */

typedef struct Product {
    int   productID;
    char  name[NAME_LEN];
    char  category[CATEGORY_LEN];
    int   quantity;
    float price;
    struct Product *next;
} Product;

/* head of the singly linked list that holds the whole inventory */
static Product *head = NULL;

/* ------------------------------------------------------------------------
 * Small input helpers.
 *
 * Every piece of user input is read with fgets() into a line buffer and
 * then parsed. This is deliberate: mixing scanf("%d", ...) with fgets()
 * for strings is a classic source of bugs (a leftover '\n' in the input
 * buffer makes the next read silently fail or loop forever). Reading
 * everything as a line first avoids that completely, and it also lets us
 * re-prompt cleanly when the user types something that isn't a valid
 * number.
 * ------------------------------------------------------------------------ */

/* Reads one line of input, strips the trailing newline, returns 0 on EOF. */
static int readLine(char *buffer, int size) {
    if (fgets(buffer, size, stdin) == NULL) {
        return 0; /* EOF or read error */
    }
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        /* Line was longer than the buffer: discard the rest of it. */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { /* discard */ }
    }
    return 1;
}

/* Prompts until the user enters an integer within [minVal, maxVal]. */
static int readIntInRange(const char *prompt, int minVal, int maxVal) {
    char line[LINE_LEN];
    while (1) {
        printf("%s", prompt);
        if (!readLine(line, sizeof(line))) {
            printf("\nInput ended unexpectedly. Exiting.\n");
            exit(EXIT_FAILURE);
        }
        char *endPtr;
        long value = strtol(line, &endPtr, 10);
        /* endPtr must point to the string's end (ignoring blanks) and at
           least one digit must have been consumed for this to be valid. */
        while (*endPtr == ' ') endPtr++;
        if (endPtr != line && *endPtr == '\0' && value >= minVal && value <= maxVal) {
            return (int)value;
        }
        printf("Please enter a whole number between %d and %d.\n", minVal, maxVal);
    }
}

/* Prompts until the user enters a non-negative integer (no upper bound). */
static int readNonNegativeInt(const char *prompt) {
    char line[LINE_LEN];
    while (1) {
        printf("%s", prompt);
        if (!readLine(line, sizeof(line))) {
            printf("\nInput ended unexpectedly. Exiting.\n");
            exit(EXIT_FAILURE);
        }
        char *endPtr;
        long value = strtol(line, &endPtr, 10);
        while (*endPtr == ' ') endPtr++;
        if (endPtr != line && *endPtr == '\0' && value >= 0) {
            return (int)value;
        }
        printf("Please enter a whole number that is 0 or more.\n");
    }
}

/* Prompts until the user enters a non-negative floating point value. */
static float readNonNegativeFloat(const char *prompt) {
    char line[LINE_LEN];
    while (1) {
        printf("%s", prompt);
        if (!readLine(line, sizeof(line))) {
            printf("\nInput ended unexpectedly. Exiting.\n");
            exit(EXIT_FAILURE);
        }
        char *endPtr;
        double value = strtod(line, &endPtr);
        while (*endPtr == ' ') endPtr++;
        if (endPtr != line && *endPtr == '\0' && value >= 0.0) {
            return (float)value;
        }
        printf("Please enter a price that is 0 or more (e.g. 199.50).\n");
    }
}

/* Prompts until the user enters a non-empty line, copied into buffer. */
static void readNonEmptyString(const char *prompt, char *buffer, int size) {
    while (1) {
        printf("%s", prompt);
        if (!readLine(buffer, size)) {
            printf("\nInput ended unexpectedly. Exiting.\n");
            exit(EXIT_FAILURE);
        }
        /* trim leading spaces */
        char *start = buffer;
        while (*start == ' ') start++;
        if (*start != '\0') {
            if (start != buffer) memmove(buffer, start, strlen(start) + 1);
            return;
        }
        printf("This field cannot be empty.\n");
    }
}

/* ------------------------------ Core logic ------------------------------ */

/* Linear search: walks the list node by node comparing productID.
   Returns the matching node, or NULL if the ID is not in the inventory. */
static Product *findProductByID(int id) {
    Product *current = head;
    while (current != NULL) {
        if (current->productID == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

static int isListEmpty(void) {
    return head == NULL;
}

static int countProducts(void) {
    int count = 0;
    Product *current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

/* --- 1. Add Product -------------------------------------------------- */
static void addProduct(void) {
    printf("\n--- Add Product ---\n");

    int id = readNonNegativeInt("Enter Product ID: ");
    if (findProductByID(id) != NULL) {
        printf("A product with ID %d already exists. Use Update instead.\n", id);
        return;
    }

    Product *node = (Product *)malloc(sizeof(Product));
    if (node == NULL) {
        printf("Memory allocation failed. Product not added.\n");
        return;
    }

    node->productID = id;
    readNonEmptyString("Enter Product Name: ", node->name, NAME_LEN);
    readNonEmptyString("Enter Category: ", node->category, CATEGORY_LEN);
    node->quantity = readNonNegativeInt("Enter Quantity: ");
    node->price = readNonNegativeFloat("Enter Price: ");
    node->next = NULL;

    /* Insert at the end of the list so products display in the order
       they were added. */
    if (head == NULL) {
        head = node;
    } else {
        Product *current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = node;
    }

    printf("Product \"%s\" (ID %d) added successfully.\n", node->name, node->productID);
}

/* --- 2. Display Products ----------------------------------------------- */
static void displayProducts(void) {
    printf("\n--- Inventory (%d product%s) ---\n", countProducts(), countProducts() == 1 ? "" : "s");
    if (isListEmpty()) {
        printf("The inventory is empty.\n");
        return;
    }

    printf("%-8s %-20s %-15s %-10s %-10s\n", "ID", "Name", "Category", "Quantity", "Price");
    printf("----------------------------------------------------------------\n");
    Product *current = head;
    while (current != NULL) {
        printf("%-8d %-20s %-15s %-10d %-10.2f\n",
               current->productID, current->name, current->category,
               current->quantity, current->price);
        current = current->next;
    }
}

/* --- 3. Search Product --------------------------------------------------*/
static void searchProduct(void) {
    printf("\n--- Search Product ---\n");
    if (isListEmpty()) {
        printf("The inventory is empty.\n");
        return;
    }
    int id = readNonNegativeInt("Enter Product ID to search: ");
    Product *found = findProductByID(id);
    if (found == NULL) {
        printf("No product found with ID %d.\n", id);
        return;
    }
    printf("Product found:\n");
    printf("  ID       : %d\n", found->productID);
    printf("  Name     : %s\n", found->name);
    printf("  Category : %s\n", found->category);
    printf("  Quantity : %d\n", found->quantity);
    printf("  Price    : %.2f\n", found->price);
}

/* --- 4. Update Product ---------------------------------------------- */
static void updateProduct(void) {
    printf("\n--- Update Product ---\n");
    if (isListEmpty()) {
        printf("The inventory is empty.\n");
        return;
    }
    int id = readNonNegativeInt("Enter Product ID to update: ");
    Product *found = findProductByID(id);
    if (found == NULL) {
        printf("No product found with ID %d.\n", id);
        return;
    }

    printf("Current details -> Quantity: %d, Price: %.2f\n", found->quantity, found->price);
    printf("What do you want to update?\n");
    printf("  1. Quantity\n");
    printf("  2. Price\n");
    printf("  3. Both\n");
    int choice = readIntInRange("Enter choice (1-3): ", 1, 3);

    if (choice == 1 || choice == 3) {
        found->quantity = readNonNegativeInt("Enter new Quantity: ");
    }
    if (choice == 2 || choice == 3) {
        found->price = readNonNegativeFloat("Enter new Price: ");
    }
    printf("Product ID %d updated successfully.\n", id);
}

/* --- 5. Delete Product -------------------------------------------------- */
static void deleteProduct(void) {
    printf("\n--- Delete Product ---\n");
    if (isListEmpty()) {
        printf("The inventory is empty.\n");
        return;
    }
    int id = readNonNegativeInt("Enter Product ID to delete: ");

    Product *current = head;
    Product *previous = NULL;
    while (current != NULL && current->productID != id) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("No product found with ID %d.\n", id);
        return;
    }

    if (previous == NULL) {
        head = current->next; /* deleting the head node */
    } else {
        previous->next = current->next;
    }
    printf("Product \"%s\" (ID %d) deleted successfully.\n", current->name, current->productID);
    free(current);
}

/* --- 6. Sort Products (Bubble Sort) -------------------------------------
 * The list is sorted by repeatedly walking it and swapping the DATA of
 * two adjacent nodes whenever they are in the wrong order (the nodes
 * themselves, and the next pointers that link them, are never touched).
 * This is bubble sort applied to a singly linked list: after each full
 * pass, the next-largest (or next-smallest) value has "bubbled" into
 * place, same as it would in an array. */

static void swapProductData(Product *a, Product *b) {
    Product temp = *a;
    /* copy everything except the "next" pointers, which must stay put */
    a->productID = b->productID;
    strcpy(a->name, b->name);
    strcpy(a->category, b->category);
    a->quantity = b->quantity;
    a->price = b->price;

    b->productID = temp.productID;
    strcpy(b->name, temp.name);
    strcpy(b->category, temp.category);
    b->quantity = temp.quantity;
    b->price = temp.price;
}

/* Returns >0 if a should come after b, <0 if before, 0 if equal,
   according to the chosen field (1=ID, 2=Quantity, 3=Price). */
static double compareByField(Product *a, Product *b, int field) {
    switch (field) {
        case 1: return (double)(a->productID - b->productID);
        case 2: return (double)(a->quantity - b->quantity);
        case 3: return (double)(a->price - b->price);
        default: return 0.0;
    }
}

static void sortProducts(void) {
    printf("\n--- Sort Products ---\n");
    int count = countProducts();
    if (count < 2) {
        printf("Need at least 2 products to sort (currently %d).\n", count);
        return;
    }

    printf("Sort by:\n  1. Product ID\n  2. Quantity\n  3. Price\n");
    int field = readIntInRange("Enter choice (1-3): ", 1, 3);

    printf("Order:\n  1. Ascending\n  2. Descending\n");
    int order = readIntInRange("Enter choice (1-2): ", 1, 2);

    int swappedAny = 1;
    while (swappedAny) {
        swappedAny = 0;
        Product *current = head;
        while (current != NULL && current->next != NULL) {
            double diff = compareByField(current, current->next, field);
            int outOfOrder = (order == 1) ? (diff > 0) : (diff < 0);
            if (outOfOrder) {
                swapProductData(current, current->next);
                swappedAny = 1;
            }
            current = current->next;
        }
    }

    printf("Products sorted by %s (%s).\n",
           field == 1 ? "Product ID" : (field == 2 ? "Quantity" : "Price"),
           order == 1 ? "ascending" : "descending");
    displayProducts();
}

/* --- 7. Low Stock Alert -------------------------------------------------- */
static void lowStockAlert(void) {
    printf("\n--- Low Stock Alert ---\n");
    if (isListEmpty()) {
        printf("The inventory is empty.\n");
        return;
    }
    int limit = readNonNegativeInt("Enter the low-stock limit: ");

    printf("Products with quantity below %d:\n", limit);
    printf("%-8s %-20s %-15s %-10s %-10s\n", "ID", "Name", "Category", "Quantity", "Price");
    printf("----------------------------------------------------------------\n");

    int found = 0;
    Product *current = head;
    while (current != NULL) {
        if (current->quantity < limit) {
            printf("%-8d %-20s %-15s %-10d %-10.2f\n",
                   current->productID, current->name, current->category,
                   current->quantity, current->price);
            found++;
        }
        current = current->next;
    }
    if (found == 0) {
        printf("(none - every product has quantity %d or more)\n", limit);
    } else {
        printf("%d product%s low on stock.\n", found, found == 1 ? " is" : "s are");
    }
}

/* --- 8. Total Inventory Value -------------------------------------------- */
static void totalInventoryValue(void) {
    printf("\n--- Total Inventory Value ---\n");
    if (isListEmpty()) {
        printf("The inventory is empty. Total value = 0.00\n");
        return;
    }

    double total = 0.0;
    Product *current = head;
    while (current != NULL) {
        total += current->quantity * (double)current->price;
        current = current->next;
    }
    printf("Total value of all stock (sum of quantity x price) = %.2f\n", total);
}

/* --- Cleanup -------------------------------------------------------------- */
static void freeInventory(void) {
    Product *current = head;
    while (current != NULL) {
        Product *toDelete = current;
        current = current->next;
        free(toDelete);
    }
    head = NULL;
}

/* --------------------------------- Menu ---------------------------------- */

static void printMenu(void) {
    printf("\n========================================\n");
    printf(" SMART INVENTORY CONTROL AND TRACKING SYSTEM\n");
    printf("========================================\n");
    printf("1. Add Product\n");
    printf("2. Display Products\n");
    printf("3. Search Product\n");
    printf("4. Update Product\n");
    printf("5. Delete Product\n");
    printf("6. Sort Products\n");
    printf("7. Low Stock Alert\n");
    printf("8. Total Inventory Value\n");
    printf("9. Exit\n");
}

int main(void) {
    int running = 1;
    while (running) {
        printMenu();
        int choice = readIntInRange("Enter your choice (1-9): ", 1, 9);
        switch (choice) {
            case 1: addProduct(); break;
            case 2: displayProducts(); break;
            case 3: searchProduct(); break;
            case 4: updateProduct(); break;
            case 5: deleteProduct(); break;
            case 6: sortProducts(); break;
            case 7: lowStockAlert(); break;
            case 8: totalInventoryValue(); break;
            case 9:
                printf("\nExiting. Freeing all inventory records...\n");
                freeInventory();
                printf("Goodbye!\n");
                running = 0;
                break;
            default:
                /* unreachable: readIntInRange already restricts to 1-9 */
                break;
        }
    }
    return 0;
}
