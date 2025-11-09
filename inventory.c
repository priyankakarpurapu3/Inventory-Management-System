#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Item {
    int id;
    char name[50];
    int quantity;
    float price;
};

FILE *fp;

// Function declarations
void addItem();
void displayItems();
void searchItem();
void modifyItem();
void deleteItem();

int main() {
    int choice;

    do {
        printf("\n===== INVENTORY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Item\n");
        printf("2. Display All Items\n");
        printf("3. Search Item\n");
        printf("4. Modify Item\n");
        printf("5. Delete Item\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addItem(); break;
            case 2: displayItems(); break;
            case 3: searchItem(); break;
            case 4: modifyItem(); break;
            case 5: deleteItem(); break;
            case 6: printf("Exiting program...\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while (choice != 6);

    return 0;
}

// Function to add (append) a new item
void addItem() {
    struct Item it;
    fp = fopen("inventory.txt", "a"); // open in append mode
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Item ID: ");
    scanf("%d", &it.id);
    printf("Enter Item Name: ");
    getchar(); // clear input buffer
    gets(it.name);
    printf("Enter Quantity: ");
    scanf("%d", &it.quantity);
    printf("Enter Price: ");
    scanf("%f", &it.price);

    fprintf(fp, "%d %s %d %.2f\n", it.id, it.name, it.quantity, it.price);
    fclose(fp);
    printf("Item added successfully!\n");
}

// Function to display all items
void displayItems() {
    struct Item it;
    fp = fopen("inventory.txt", "r");
    if (fp == NULL) {
        printf("No data found!\n");
        return;
    }

    printf("\n%-10s %-20s %-10s %-10s\n", "ID", "Name", "Quantity", "Price");
    printf("------------------------------------------------------------\n");

    while (fscanf(fp, "%d %s %d %f", &it.id, it.name, &it.quantity, &it.price) == 4) {
        printf("%-10d %-20s %-10d %-10.2f\n", it.id, it.name, it.quantity, it.price);
    }

    fclose(fp);
}

// Function to search an item by ID
void searchItem() {
    struct Item it;
    int id, found = 0;
    fp = fopen("inventory.txt", "r");

    if (fp == NULL) {
        printf("File not found!\n");
        return;
    }

    printf("Enter ID to search: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %d %f", &it.id, it.name, &it.quantity, &it.price) == 4) {
        if (it.id == id) {
            printf("\nItem Found!\n");
            printf("ID: %d\nName: %s\nQuantity: %d\nPrice: %.2f\n",
                   it.id, it.name, it.quantity, it.price);
            found = 1;
            break;
        }
    }

    if (!found)
        printf(" Item not found!\n");

    fclose(fp);
}

// Function to modify an existing item
void modifyItem() {
    struct Item it;
    int id, found = 0;
    FILE *ft;

    fp = fopen("inventory.txt", "r");
    ft = fopen("temp.txt", "w");

    if (fp == NULL || ft == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Item ID to modify: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %d %f", &it.id, it.name, &it.quantity, &it.price) == 4) {
        if (it.id == id) {
            printf("Enter new name: ");
            getchar();
            gets(it.name);
            printf("Enter new quantity: ");
            scanf("%d", &it.quantity);
            printf("Enter new price: ");
            scanf("%f", &it.price);
            found = 1;
        }
        fprintf(ft, "%d %s %d %.2f\n", it.id, it.name, it.quantity, it.price);
    }

    fclose(fp);
    fclose(ft);
    remove("inventory.txt");
    rename("temp.txt", "inventory.txt");

    if (found)
        printf(" Item modified successfully!\n");
    else
        printf(" Item not found!\n");
}

// Function to delete an item
void deleteItem() {
    struct Item it;
    int id, found = 0;
    FILE *ft;

    fp = fopen("inventory.txt", "r");
    ft = fopen("temp.txt", "w");

    if (fp == NULL || ft == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Item ID to delete: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %d %f", &it.id, it.name, &it.quantity, &it.price) == 4) {
        if (it.id != id)
            fprintf(ft, "%d %s %d %.2f\n", it.id, it.name, it.quantity, it.price);
        else
            found = 1;
    }

    fclose(fp);
    fclose(ft);
    remove("inventory.txt");
    rename("temp.txt", "inventory.txt");

    if (found)
        printf(" Item deleted successfully!\n");
    else
        printf("Item not found!\n");
}
/*

---

🧾 SAMPLE OUTPUT

▶ Add Items

===== INVENTORY MANAGEMENT SYSTEM =====
1. Add Item
2. Display All Items
3. Search Item
4. Modify Item
5. Delete Item
6. Exit
Enter your choice: 1
Enter Item ID: 101
Enter Item Name: Laptop
Enter Quantity: 10
Enter Price: 55000
✅ Item added successfully!

Enter your choice: 1
Enter Item ID: 102
Enter Item Name: Mouse
Enter Quantity: 50
Enter Price: 500
✅ Item added successfully!


---

▶ Display Items

Enter your choice: 2

ID         Name                 Quantity  Price     
------------------------------------------------------------
101        Laptop               10        55000.00
102        Mouse                50        500.00


---

▶ Search Item

Enter your choice: 3
Enter ID to search: 101

Item Found!
ID: 101
Name: Laptop
Quantity: 10
Price: 55000.00


---

▶ Modify Item

Enter your choice: 4
Enter Item ID to modify: 102
Enter new name: Wireless_Mouse
Enter new quantity: 60
Enter new price: 700
✅ Item modified successfully!


---

▶ Delete Item

Enter your choice: 5
Enter Item ID to delete: 101
✅ Item deleted successfully!


---

▶ Display After Deletion

ID         Name                 Quantity  Price     
------------------------------------------------------------
102        Wireless_Mouse        60        700.00


---

📂 File content (inventory.txt after all operations)

102 Wireless_Mouse 60 700.00


---
*/