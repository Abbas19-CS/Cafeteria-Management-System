#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MENU_FILE "menu.txt"
#define CUSTOMERS_FILE "customers.txt"
#define ORDERS_FILE "orders.txt"

void adminPanel();
void addNewItem();
void updateItem();
void removeItem();
void showMenuItems();
void showCustomerList();
void showAllOrders();
void checkLowStock();
void generateDailyReport();

void adminPanel()
{
    int choice;
    while (1)
    {
        printf("\n=========== ADMIN PANEL ===========\n");
        printf("1. Add New Item\n2. Edit Item\n3. Delete Item\n4. View All Menu Items\n");
        printf("5. View Customer List\n6. View All Orders\n7. Low Stock Alert\n");
        printf("8. Generate Daily Sales Report\n9. Return to Main Menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1)
            addNewItem();
        else if (choice == 2)
            updateItem();
        else if (choice == 3)
            removeItem();
        else if (choice == 4)
            showMenuItems();
        else if (choice == 5)
            showCustomerList();
        else if (choice == 6)
            showAllOrders();
        else if (choice == 7)
            checkLowStock();
        else if (choice == 8)
            generateDailyReport();
        else if (choice == 9)
            break;
        else
            printf("Invalid choice! Try again.\n");
    }
}

void addNewItem()
{
    int id, price, stock;
    char name[50];
    FILE *file = fopen(MENU_FILE, "a");
    if (!file)
    {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Item ID: ");
    scanf("%d", &id);
    printf("Enter Item Name: ");
    scanf(" %[^\n]", name);
    printf("Enter Price: ");
    scanf("%d", &price);
    printf("Enter Stock Quantity: ");
    scanf("%d", &stock);

    fprintf(file, "%d,%s,%d,%d\n", id, name, price, stock);
    fclose(file);
    printf("Item added successfully!\n");
}

void showMenuItems()
{
    FILE *file = fopen(MENU_FILE, "r");
    if (!file)
    {
        printf("No menu items found!\n");
        return;
    }

    int id, price, stock;
    char name[50];
    printf("\n%-5s %-20s %-10s %-10s\n", "ID", "Item Name", "Price", "Stock");
    printf("-----------------------------------------------\n");

    while (fscanf(file, "%d,%49[^,],%d,%d", &id, name, &price, &stock) == 4)
        printf("%-5d %-20s %-10d %-10d\n", id, name, price, stock);

    fclose(file);
}

void updateItem()
{
    int searchId, found = 0;
    int id, price, stock;
    char name[50];
    printf("Enter Item ID to update: ");
    scanf("%d", &searchId);

    FILE *file = fopen(MENU_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!file || !temp)
    {
        printf("File error!\n");
        return;
    }

    while (fscanf(file, "%d,%49[^,],%d,%d", &id, name, &price, &stock) == 4)
    {
        if (id == searchId)
        {
            printf("New Name: ");
            scanf(" %[^\n]", name);
            printf("New Price: ");
            scanf("%d", &price);
            printf("New Stock: ");
            scanf("%d", &stock);
            found = 1;
        }
        fprintf(temp, "%d,%s,%d,%d\n", id, name, price, stock);
    }
    fclose(file);
    fclose(temp);
    remove(MENU_FILE);
    rename("temp.txt", MENU_FILE);
    if (found)
        printf("Item updated successfully!\n");
    else
        printf("Item not found.\n");
}

void removeItem()
{
    int deleteId, found = 0;
    int id, price, stock;
    char name[50];
    printf("Enter Item ID to delete: ");
    scanf("%d", &deleteId);

    FILE *file = fopen(MENU_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!file || !temp)
    {
        printf("Error opening files!\n");
        return;
    }

    while (fscanf(file, "%d,%49[^,],%d,%d", &id, name, &price, &stock) == 4)
    {
        if (id == deleteId)
        {
            found = 1;
            continue;
        }
        fprintf(temp, "%d,%s,%d,%d\n", id, name, price, stock);
    }
    fclose(file);
    fclose(temp);
    remove(MENU_FILE);
    rename("temp.txt", MENU_FILE);
    if (found)
        printf("Item deleted successfully!\n");
    else
        printf("Item ID not found.\n");
}

void showCustomerList()
{
    FILE *file = fopen(CUSTOMERS_FILE, "r");
    if (!file)
    {
        printf("No customers found!\n");
        return;
    }
    char name[50];
    int total;
    printf("\n%-20s %-10s\n", "Customer Name", "Orders");
    printf("------------------------------------------\n");
    while (fscanf(file, "%49[^,],%d", name, &total) == 2)
        printf("%-20s %-10d\n", name, total);
    fclose(file);
}

void showAllOrders()
{
    FILE *file = fopen(ORDERS_FILE, "r");
    if (!file)
    {
        printf("No orders found!\n");
        return;
    }
    char name[50];
    int id, qty, bill;
    printf("\n%-20s %-8s %-8s %-10s\n", "Customer", "ItemID", "Qty", "Bill");
    printf("-----------------------------------------------------\n");
    while (fscanf(file, "%49[^,],%d,%d,%d", name, &id, &qty, &bill) == 4)
        printf("%-20s %-8d %-8d %-10d\n", name, id, qty, bill);
    fclose(file);
}

void checkLowStock()
{
    FILE *file = fopen(MENU_FILE, "r");
    if (!file)
    {
        printf("Menu file missing!\n");
        return;
    }
    int id, price, stock, alert = 0;
    char name[50];
    //item with stock<=5
    while (fscanf(file, "%d,%49[^,],%d,%d", &id, name, &price, &stock) == 4)
        if (stock <= 5)
        {
            printf("ID:%d | Name:%s | Stock:%d\n", id, name, stock);
            alert = 1;
        }
    if (!alert)
        printf("All items have sufficient stock.\n");
    fclose(file);
}

void generateDailyReport()
{
    FILE *file = fopen(ORDERS_FILE, "r");
    if (!file)
    {
        printf("No orders found. Report cannot be generated.\n");
        return;
    }
    FILE *report = fopen("daily_report.txt", "w");
    if (!report)
    {
        printf("Could not create report file.\n");
        fclose(file);
        return;
    }

    char name[50];
    int id, qty, bill;
    int totalOrders = 0, totalItems = 0, totalRevenue = 0;
    int itemQty[200] = {0}, itemSales[200] = {0};

    while (fscanf(file, "%49[^,],%d,%d,%d", name, &id, &qty, &bill) == 4)
    {
        totalOrders++;
        totalItems += qty;
        totalRevenue += bill;
        if (id < 200)
        {
            itemQty[id] += qty;
            itemSales[id] += bill;
        }
    }
    fclose(file);

    fprintf(report, "========= DAILY SALES REPORT =========\nTotal Orders: %d\nTotal Items Sold: %d\nTotal Revenue: %d\n\nItem-wise Sales:\n", totalOrders, totalItems, totalRevenue);
    printf("\n========= DAILY SALES REPORT =========\nTotal Orders: %d\nTotal Items Sold: %d\nTotal Revenue: %d\n\nItem-wise Sales:\n", totalOrders, totalItems, totalRevenue);

    for (int i = 0; i < 200; i++)
    {
        if (itemQty[i] > 0)
        {
            fprintf(report, "Item %d -> Qty:%d | Sales:%d\n", i, itemQty[i], itemSales[i]);
            printf("Item %d -> Qty:%d | Sales:%d\n", i, itemQty[i], itemSales[i]);
        }
    }
    fclose(report);
}
