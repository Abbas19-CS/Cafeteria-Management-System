#include <stdio.h>
#include "auth.h"     

int main() {
    int choice;

    while(1) {
        printf("\n===== MAIN MENU =====\n");
        printf("1. Login\n");
        printf("2. Signup\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                login();
                break;

            case 2:
                signup();
                break;

            case 3:
                printf("Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}
