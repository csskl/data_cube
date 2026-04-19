#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

typedef struct {
    char store[10];
    char product[10];
    char season[10];
    double sales;
} Base;

typedef struct {
    char store[10];
    char product[10];
    char season[10];
    double sum_sales; 
    int count;       
} Aggre;

int main() {
    Base base_table[] = {
        {"S1", "P1", "Spring", 6.0},
        {"S1", "P2", "Spring", 12.0},
        {"S2", "P1", "Fall", 9.0}
    };
    int num_records = 3;
    printf("Store        Product        Season        AVG(Sales)\n");
    for (int mask = 0; mask < 8; mask++) {
        Aggre groups[10] = {0}; 
        int num_groups = 0;

        for (int i = 0; i < num_records; i++) {
            char current_store[10], current_product[10], current_season[10];

            if ((mask & 1) != 0) strcpy(current_store, "*");
            else strcpy(current_store, base_table[i].store);

            if ((mask & 2) != 0) strcpy(current_product, "*");
            else strcpy(current_product, base_table[i].product);

            if ((mask & 4) != 0) strcpy(current_season, "*");
            else strcpy(current_season, base_table[i].season);

            int found_idx = -1;
            for (int j = 0; j < num_groups; j++) {
                if (strcmp(groups[j].store, current_store) == 0 &&
                    strcmp(groups[j].product, current_product) == 0 &&
                    strcmp(groups[j].season, current_season) == 0) {
                    found_idx = j;
                    break;
                }
            }
            if (found_idx != -1) {
                groups[found_idx].sum_sales += base_table[i].sales;
                groups[found_idx].count++;
            }
            else {
                strcpy(groups[num_groups].store, current_store);
                strcpy(groups[num_groups].product, current_product);
                strcpy(groups[num_groups].season, current_season);
                groups[num_groups].sum_sales = base_table[i].sales;
                groups[num_groups].count = 1;
                num_groups++;
            }
        }

        for (int i = 0; i < num_groups; i++) {
            double avg = groups[i].sum_sales / groups[i].count;
            printf("%10s  %10s  %10s  %10.1f\n",groups[i].store, groups[i].product, groups[i].season, avg);
        }
    }

    return 0;
}