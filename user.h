#ifndef USER_H
#define USER_H

void userPanel();
void showMenuAndBuy();
void placeOrder(int itemID, int qty, char buyerName[]);
void cancelOrder();
int getCustomerTotal(char name[]);
void updateCustomer(char name[], int purchased);


#endif
