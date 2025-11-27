#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MENU_FILE "menu.txt"
#define ORDERS_FILE "orders.txt"
#define CUSTOMERS_FILE "customers.txt"

void userPanel();
void showMenuAndBuy();
void placeOrder(int itemID, int qty, char buyerName[]);
void cancelOrder();
int getCustomerTotal(char name[]);
void updateCustomer(char name[], int purchased);

void userPanel()
{
    int choice;
    while (1)
    {
        printf("\n================ USER PANEL ================\n");
        printf("1. Show Menu & Buy Items\n");
        printf("2. Cancel Your Order\n");
        printf("3. Exit to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1)
            showMenuAndBuy();
        else if (choice == 2)
            cancelOrder();
        else if (choice == 3)
            break;
        else
            printf("Invalid option! Try again.\n");
    }
}

// Show menu and buy
void showMenuAndBuy()
{
    FILE *fp = fopen(MENU_FILE, "r");
    if (!fp)
    {
        printf("Menu file missing!\n");
        return;
    }

    int id, price, stock;
    char itemName[50];

    printf("\n============= MENU ITEMS =============\n");
    printf("ID   Item Name                Price   Stock\n");
    printf("-----------------------------------------------\n");

    while (fscanf(fp, "%d,%49[^,],%d,%d", &id, itemName, &price, &stock) == 4)
    {
        printf("%-4d %-22s %-7d %-5d\n", id, itemName, price, stock);
    }
    fclose(fp);

    int buyID, qty;
    char buyerName[50];

    printf("\nEnter your username: ");
    scanf(" %[^\n]", buyerName);

    printf("Enter Item ID to buy: ");
    scanf("%d", &buyID);

    printf("Enter quantity: ");
    scanf("%d", &qty);

    placeOrder(buyID, qty, buyerName);
}

// Place order
void placeOrder(int itemID, int qty, char buyerName[])
{
    int previousCount = getCustomerTotal(buyerName);
    int isLoyal = (previousCount >= 5) ? 1 : 0;

    FILE *menu = fopen(MENU_FILE, "r");
    FILE *tempMenu = fopen("tempMenu.txt", "w");
    if (!menu || !tempMenu)
    {
        printf("Error opening menu file!\n");
        return;
    }

    int id, price, stock;
    char itemName[50];
    int found = 0, totalBill = 0;

    while (fscanf(menu, "%d,%49[^,],%d,%d", &id, itemName, &price, &stock) == 4)
    {
        if (id == itemID)
        {
            if (qty > stock)
            {
                printf("Not enough stock!\n");
                fclose(menu);
                fclose(tempMenu);
                remove("tempMenu.txt");
                return;
            }
            found = 1;
            stock -= qty;
            totalBill = qty * price;
        }
        fprintf(tempMenu, "%d,%s,%d,%d\n", id, itemName, price, stock);
    }
    fclose(menu);
    fclose(tempMenu);
    remove(MENU_FILE);
    rename("tempMenu.txt", MENU_FILE);

    if (!found)
    {
        printf("Item not found!\n");
        return;
    }

    int discountPercent = 0;
    char coupon[20];

    if (isLoyal)
    {
        discountPercent = 20;
        printf("\nLOYAL customer! 20%% discount applied.\n");
    }
    else
    {
        printf("\nDo you have a coupon? Enter code or type NO: ");
        scanf("%s", coupon);
        if (strcmp(coupon, "NOV2025") == 0)
        {
            discountPercent = 10;
            printf("Coupon applied! 10%% discount.\n");
        }
    }

    int discountAmount = (totalBill * discountPercent) / 100;
    int finalBill = totalBill - discountAmount;

    // Save order
    FILE *order = fopen(ORDERS_FILE, "a");
    if (!order)
    {
        printf("Error saving order!\n");
        return;
    }
    fprintf(order, "%s,%d,%d,%d\n", buyerName, itemID, qty, finalBill);
    fclose(order);

    updateCustomer(buyerName, qty);

    printf("\nOrder placed successfully!\n");
    printf("Name: %s\nItem ID: %d\nQuantity: %d\nOriginal Bill: %d\nDiscount: %d\nFinal Bill: %d\n",
           buyerName, itemID, qty, totalBill, discountAmount, finalBill);
}

// Get previous purchase count
int getCustomerTotal(char name[])
{
    FILE *fp = fopen("customers.txt", "r");
    if (!fp) return 0;

    char cname[50];
    int qty;
    int total = 0;

  
    while (fscanf(fp, " %49[^,],%d ", cname, &qty) == 2)
    {
        if (strcmp(cname, name) == 0)
        {
            total += qty;
        }
    }

    fclose(fp);
    return total;
}


// Update customer purchase count
void updateCustomer(char name[], int purchased)
{
    FILE *fp = fopen(CUSTOMERS_FILE, "r");
    FILE *temp = fopen("tempCust.txt", "w");

    char cname[50];
    int qty;
    int found = 0;

    if (fp)
    {
        while (fscanf(fp, " %49[^,],%d ", cname, &qty) == 2)
        {
            if (strcmp(cname, name) == 0)
            {
                qty += purchased;
                found = 1;
            }

            fprintf(temp, "%s,%d\n", cname, qty);
        }
        fclose(fp);
    }

   
    if (!found)
        fprintf(temp, "%s,%d\n", name, purchased);

    fclose(temp);

    remove(CUSTOMERS_FILE);
    rename("tempCust.txt", CUSTOMERS_FILE);
}

// Cancel order
void cancelOrder()
{
    char userName[50];
    int itemId;

    printf("\n=========== CANCEL ORDER ===========\n");
    printf("Enter your username: ");
    scanf(" %[^\n]", userName);
    printf("Enter Item ID to cancel: ");
    scanf("%d", &itemId);

    FILE *ord = fopen(ORDERS_FILE, "r");
    FILE *tempO = fopen("tempOrders.txt", "w");
    if (!ord || !tempO)
    {
        printf("Error opening orders file!\n");
        return;
    }

    char name[50];
    int id, qty, bill;
    int found = 0;
    int cancelledQty = 0;

    while (fscanf(ord, " %49[^,],%d,%d,%d", name, &id, &qty, &bill) == 4)
    {
        if (strcmp(name, userName) == 0 && id == itemId)
        {
            found = 1;
            cancelledQty = qty;  
            continue;  
        }

        fprintf(tempO, "%s,%d,%d,%d\n", name, id, qty, bill);
    }

    fclose(ord);
    fclose(tempO);

    remove(ORDERS_FILE);
    rename("tempOrders.txt", ORDERS_FILE);

    if (!found)
    {
        printf("No matching order found!\n");
        return;
    }

    // Restore stock in menu
    FILE *menu = fopen(MENU_FILE, "r");
    FILE *tempM = fopen("tempMenu.txt", "w");
    int mid, price, stock;
    char mname[50];

    while (fscanf(menu, "%d,%49[^,],%d,%d", &mid, mname, &price, &stock) == 4)
    {
        if (mid == itemId)
            stock += cancelledQty;

        fprintf(tempM, "%d,%s,%d,%d\n", mid, mname, price, stock);
    }

    fclose(menu);
    fclose(tempM);

    remove(MENU_FILE);
    rename("tempMenu.txt", MENU_FILE);

    // Update customers.txt to decrease purchase count
    FILE *cust = fopen(CUSTOMERS_FILE, "r");
    FILE *tempC = fopen("tempCust.txt", "w");
    char cname[50];
    int cqty;

    while (fscanf(cust, " %49[^,],%d ", cname, &cqty) == 2)
    {
        if (strcmp(cname, userName) == 0)
        {
            cqty -= cancelledQty;
            if (cqty < 0) cqty = 0; // avoid negative numbers
        }
        fprintf(tempC, "%s,%d\n", cname, cqty);
    }

    fclose(cust);
    fclose(tempC);

    remove(CUSTOMERS_FILE);
    rename("tempCust.txt", CUSTOMERS_FILE);

    printf("Your order has been cancelled successfully!\n");
}
