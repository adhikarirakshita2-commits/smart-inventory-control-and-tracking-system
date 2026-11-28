# Smart Inventory Control and Tracking System

A working C program built from the project synopsis (Data Structure Using C, 23M15CA111, MCA, Jaypee Institute of Information Technology, Noida). It manages shop inventory using a singly linked list, with all 8 features from the synopsis, menu-driven.

## Requirements

- A C compiler (`gcc` is assumed below). Works on Linux, macOS, and Windows (via MinGW or WSL).

## How to run it

```bash
gcc -Wall -Wextra -std=c11 -o inventory inventory.c
./inventory
```

Or with the included Makefile:

```bash
make        # builds the program
make run    # builds (if needed) and runs it
make clean  # removes the compiled binary
```

On Windows without `make`, just run the `gcc` command above, then `inventory.exe`.

## How it satisfies the synopsis

**Data structures and algorithms used** (`inventory.c`):

| Synopsis requirement | Where it is in the code |
|---|---|
| Structure | `struct Product` (productID, name[50], category[30], quantity, price) |
| Singly Linked List | Each `Product` has a `next` pointer; `head` is the list's entry point. Products are added/deleted by relinking pointers, not by shifting array elements. |
| Linear Search | `findProductByID()` walks the list node by node comparing `productID`. Used by Search, Update, and Delete. |
| Bubble Sort | `sortProducts()` repeatedly walks the list and swaps adjacent nodes' *data* (not the pointers) whenever they're out of order — the same bubble-sort idea as on an array, adapted to a linked list. |

**All 8 features**, each its own function:

1. **Add Product** — `addProduct()` — rejects a duplicate ID instead of creating a second record with the same key.
2. **Display Products** — `displayProducts()` — prints every product in a formatted table.
3. **Search Product** — `searchProduct()` — looks up by ID using linear search.
4. **Update Product** — `updateProduct()` — changes quantity, price, or both, after finding the product by ID.
5. **Delete Product** — `deleteProduct()` — removes a node by ID and relinks the list (handles deleting the first node, a middle node, or reports "not found").
6. **Sort Products** — `sortProducts()` — by Product ID, Quantity, or Price; ascending or descending (bubble sort).
7. **Low Stock Alert** — `lowStockAlert()` — asks for a limit, lists every product with quantity below it.
8. **Total Inventory Value** — `totalInventoryValue()` — sums quantity × price across every product.

Exit (`9`) frees every linked-list node before the program ends, so there is nothing left on the heap.

## Verification already done

- **Compiles with zero warnings**: `gcc -Wall -Wextra -Wpedantic -std=c11` produces no warnings at all.
- **Tested with two input scripts** (included):
  - `test_input_main.txt` — a full run: add 5 products, reject a duplicate ID, display, search (found + not found), update (quantity + price together), delete (head node + a missing ID), sort by all 3 fields in both directions, low-stock alert at two different limits, total inventory value, exit.
    Expected result, checked by hand: after the update and one deletion, the four remaining products (Mouse qty 20 @ 450, Monitor qty 2 @ 8000, Notebook qty 50 @ 40, Pen qty 100 @ 10) give a total value of `20×450 + 2×8000 + 50×40 + 100×10 = 28000.00`, which is exactly what the program prints.
  - `test_input_edge.txt` — edge cases: invalid menu input (letters, out-of-range numbers), negative quantity/price (both rejected and re-prompted), sorting with fewer than 2 products, and every operation (search/update/delete/low-stock/total value) attempted on an empty inventory.
  - Captured outputs are saved as `sample_output_main.txt` and `sample_output_edge.txt` so you can compare a fresh run against them.
- **Checked for memory leaks with `valgrind --leak-check=full`** on both scripts: `0 errors`, every byte allocated with `malloc` is freed. No leaks, no invalid reads/writes.

To replay the tests yourself:

```bash
gcc -Wall -Wextra -std=c11 -o inventory inventory.c
./inventory < test_input_main.txt
./inventory < test_input_edge.txt
```

(or `make test`)

## Project structure

```
inventory.c              the whole program (menu + all 8 features)
Makefile                 build / run / test / clean
test_input_main.txt      scripted input for the full feature walkthrough
test_input_edge.txt      scripted input for edge cases (invalid input, empty list)
sample_output_main.txt   captured output of the main test, for comparison
sample_output_edge.txt   captured output of the edge-case test, for comparison
```

## Known limitations (worth mentioning in your demo)

- Data is in memory only — it's lost when the program exits. Saving to a file is a natural next step (and matches the "Future Scope" most synopses mention).
- Bubble sort is O(n²); fine for a shop's product list in a classroom project, slow for very large inventories.
- Linear search is O(n); a sorted structure plus binary search, or a hash table, would be faster for a large catalog but isn't what the synopsis's data-structure list asked for.
- Single-user, single-session, console-only — no concurrent access, no persistence, no GUI.
