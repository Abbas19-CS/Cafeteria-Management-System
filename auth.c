#include <stdio.h>
#include <string.h>
#include "admin.h"
#include "user.h"

#define ADMIN_USERNAME "admin"
#define ADMIN_PASSWORD "admin123"

void signup() {
    char username[50];
    char password[50];
    char fileUser[50], filePass[50];

    printf("Enter username(without spaces): ");
    scanf("%s", username);

    // Check if username already exists
    FILE *fpCheck = fopen("users.txt", "r");
    if (fpCheck != NULL) {
        while (fscanf(fpCheck, "%s %s", fileUser, filePass) != EOF) {
            if (strcmp(username, fileUser) == 0) {
                fclose(fpCheck);
                printf("Username already taken! Choose another username.\n");
                return;  
            }
        }
        fclose(fpCheck);
    }


    printf("Enter password: ");
    scanf("%s", password);

    FILE *fp = fopen("users.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    fprintf(fp, "%s %s\n", username, password);
    fclose(fp);

    printf("Signup successful!\n");
}


int login() {
    char username[50], password[50];
    char fileUser[50], filePass[50];

    printf("Enter username: ");
    scanf("%s", username);

    printf("Enter password: ");
    scanf("%s", password);

        if (strcmp(username, ADMIN_USERNAME) == 0 && strcmp(password, ADMIN_PASSWORD) == 0) {
        printf("Admin login successful!\n");
        adminPanel();
        return 2;  
    }


    FILE *fp = fopen("users.txt", "r"); 
    if (fp == NULL) {
        printf("No users found!\n");
        return 0;
    }

    while (fscanf(fp, "%s %s", fileUser, filePass) != EOF) {
        if (strcmp(username, fileUser) == 0 && strcmp(password, filePass) == 0) {
            fclose(fp);
            printf("Login successful!\n");
            userPanel();
            return 1;
        }
    }

    fclose(fp);
    printf("Invalid username or password.\n");


    return 0;
}
