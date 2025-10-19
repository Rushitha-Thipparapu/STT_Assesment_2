#include <stdio.h>
#include <string.h>

#define max_users 100

int main() {
    int choice;
    int total = 0;
    char names[max_users][50];
    int accno[max_users];
    float balance[max_users];
    int i, j;
    float total_balance = 0;
    int highest_index = -1;
    int lowest_index = -1;

    while (1) {
        printf("\nmenu:\n");
        printf("1. add account\n");
        printf("2. show all accounts\n");
        printf("3. deposit money\n");
        printf("4. withdraw money\n");
        printf("5. search account\n");
        printf("6. sort by balance\n");
        printf("7. delete account\n");
        printf("8. show summary\n");
        printf("9. transfer money\n");
        printf("10. update name\n");
        printf("11. exit\n");
        printf("enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            if (total >= max_users) {
                printf("limit reached\n");
                continue;
            }
            char temp_name[50];
            int temp_acc;
            float temp_bal;
            printf("enter name: ");
            scanf("%s", temp_name);
            printf("enter account number: ");
            scanf("%d", &temp_acc);
            int exists = 0;
            for (i = 0; i < total; i++) {
                if (accno[i] == temp_acc) {
                    exists = 1;
                    break;
                }
            }
            if (exists) {
                printf("account already exists\n");
                continue;
            }
            printf("enter initial balance: ");
            scanf("%f", &temp_bal);
            strcpy(names[total], temp_name);
            accno[total] = temp_acc;
            balance[total] = temp_bal;
            total++;
            printf("account added\n");
        }
        else if (choice == 2) {
            if (total == 0) {
                printf("no records\n");
            } else {
                printf("\naccno\tname\tbalance\n");
                for (i = 0; i < total; i++) {
                    printf("%d\t%s\t%.2f\n", accno[i], names[i], balance[i]);
                }
            }
        }
        else if (choice == 3) {
            if (total == 0) {
                printf("no accounts\n");
                continue;
            }
            int num;
            float amt;
            int found = 0;
            printf("enter account number: ");
            scanf("%d", &num);
            for (i = 0; i < total; i++) {
                if (accno[i] == num) {
                    printf("enter amount to deposit: ");
                    scanf("%f", &amt);
                    if (amt <= 0) {
                        printf("invalid amount\n");
                        found = 1;
                        break;
                    }
                    balance[i] += amt;
                    printf("updated balance: %.2f\n", balance[i]);
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf("account not found\n");
            }
        }
        else if (choice == 4) {
            if (total == 0) {
                printf("no accounts\n");
                continue;
            }
            int num;
            float amt;
            int found = 0;
            printf("enter account number: ");
            scanf("%d", &num);
            for (i = 0; i < total; i++) {
                if (accno[i] == num) {
                    printf("enter amount to withdraw: ");
                    scanf("%f", &amt);
                    if (amt <= 0) {
                        printf("invalid amount\n");
                    } else if (amt > balance[i]) {
                        printf("insufficient balance\n");
                    } else {
                        balance[i] -= amt;
                        printf("updated balance: %.2f\n", balance[i]);
                    }
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf("account not found\n");
            }
        }
        else if (choice == 5) {
            if (total == 0) {
                printf("no accounts\n");
                continue;
            }
            int num;
            int found = 0;
            printf("enter account number to search: ");
            scanf("%d", &num);
            for (i = 0; i < total; i++) {
                if (accno[i] == num) {
                    printf("found: %s has %.2f\n", names[i], balance[i]);
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf("not found\n");
            }
        }
        else if (choice == 6) {
            if (total < 2) {
                printf("not enough accounts\n");
                continue;
            }
            for (i = 0; i < total - 1; i++) {
                for (j = 0; j < total - i - 1; j++) {
                    if (balance[j] < balance[j + 1]) {
                        float tempb = balance[j];
                        balance[j] = balance[j + 1];
                        balance[j + 1] = tempb;

                        int tempa = accno[j];
                        accno[j] = accno[j + 1];
                        accno[j + 1] = tempa;

                        char tempn[50];
                        strcpy(tempn, names[j]);
                        strcpy(names[j], names[j + 1]);
                        strcpy(names[j + 1], tempn);
                    }
                }
            }
            printf("sorted by balance\n");
        }
        else if (choice == 7) {
            if (total == 0) {
                printf("no accounts\n");
                continue;
            }
            int num;
            int found = 0;
            printf("enter account number to delete: ");
            scanf("%d", &num);
            for (i = 0; i < total; i++) {
                if (accno[i] == num) {
                    for (j = i; j < total - 1; j++) {
                        strcpy(names[j], names[j + 1]);
                        accno[j] = accno[j + 1];
                        balance[j] = balance[j + 1];
                    }
                    total--;
                    found = 1;
                    printf("account deleted\n");
                    break;
                }
            }
            if (!found) {
                printf("not found\n");
            }
        }
        else if (choice == 8) {
            if (total == 0) {
                printf("no data\n");
                continue;
            }
            total_balance = 0;
            highest_index = 0;
            lowest_index = 0;
            for (i = 0; i < total; i++) {
                total_balance += balance[i];
                if (balance[i] > balance[highest_index]) highest_index = i;
                if (balance[i] < balance[lowest_index]) lowest_index = i;
            }
            printf("total accounts: %d\n", total);
            printf("total balance in bank: %.2f\n", total_balance);
            printf("highest balance: %s (%.2f)\n", names[highest_index], balance[highest_index]);
            printf("lowest balance: %s (%.2f)\n", names[lowest_index], balance[lowest_index]);
            float avg = total_balance / total;
            printf("average balance: %.2f\n", avg);
            int above = 0, below = 0;
            for (i = 0; i < total; i++) {
                if (balance[i] >= avg) above++;
                else below++;
            }
            printf("accounts above avg: %d, below avg: %d\n", above, below);
        }
        else if (choice == 9) {
            if (total < 2) {
                printf("need at least 2 accounts\n");
                continue;
            }
            int from_acc, to_acc;
            float amt;
            int from_idx = -1, to_idx = -1;
            printf("enter from account: ");
            scanf("%d", &from_acc);
            printf("enter to account: ");
            scanf("%d", &to_acc);
            printf("enter amount: ");
            scanf("%f", &amt);
            for (i = 0; i < total; i++) {
                if (accno[i] == from_acc) from_idx = i;
                if (accno[i] == to_acc) to_idx = i;
            }
            if (from_idx == -1 || to_idx == -1) {
                printf("account not found\n");
            } else if (amt <= 0) {
                printf("invalid amount\n");
            } else if (balance[from_idx] < amt) {
                printf("not enough balance\n");
            } else {
                balance[from_idx] -= amt;
                balance[to_idx] += amt;
                printf("transfer successful\n");
                printf("%s new balance: %.2f\n", names[from_idx], balance[from_idx]);
                printf("%s new balance: %.2f\n", names[to_idx], balance[to_idx]);
            }
        }
        else if (choice == 10) {
            if (total == 0) {
                printf("no accounts\n");
                continue;
            }
            int num;
            char new_name[50];
            printf("enter account number to rename: ");
            scanf("%d", &num);
            int found = 0;
            for (i = 0; i < total; i++) {
                if (accno[i] == num) {
                    printf("enter new name: ");
                    scanf("%s", new_name);
                    strcpy(names[i], new_name);
                    printf("name updated\n");
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf("account not found\n");
            }
        }
        else if (choice == 11) {
            printf("exit\n");
            break;
        }
        else {
            printf("invalid choice\n");
        }
    }

    return 0;
}