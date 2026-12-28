/*
 * Session 1: Procedural vs Object Thinking
 * File: society_procedural.c
 *
 * Demonstrates the limitations of procedural C:
 *   - All flat data lives in global arrays (no encapsulation).
 *   - Any function (even one with no parameters) or main() can modify
 *     the maintenance dues directly without any protection or validation.
 *
 * Constraint: Keeps all flat data in global arrays; uses no structures.
 * Currency: Monthly maintenance dues are in Indian Rupees (Rs. / INR),
 *           initially between 500 and 3000.
 */

#include <stdio.h>

#define NUM_FLATS 5

/* Global arrays storing society register data (no encapsulation) */
int flat_numbers[NUM_FLATS] = {101, 102, 103, 104, 105};
char owner_names[NUM_FLATS][30] = {"Aarav", "Priya", "Rohan", "Meera", "Kabir"};
int dues[NUM_FLATS] = {1200, 1500, 800, 2500, 3000};

/* Displays all five flats and their current maintenance dues */
void show_all(void) {
    printf("\n+-------+---------+------------+----------------+\n");
    printf("| Index | Flat No | Owner Name | Due (Rs.)      |\n");
    printf("+-------+---------+------------+----------------+\n");
    for (int i = 0; i < NUM_FLATS; i++) {
        printf("| %-5d | %-7d | %-10s | Rs. %-10d |\n",
               i, flat_numbers[i], owner_names[i], dues[i]);
    }
    printf("+-------+---------+------------+----------------+\n");
}

/* Reduces one flat's maintenance due by the given amount */
void pay_due(int index, int amount) {
    if (index < 0 || index >= NUM_FLATS) {
        printf("\nError: Invalid flat index %d.\n", index);
        return;
    }
    dues[index] -= amount;
    printf("\nPayment recorded: Flat %d (%s) paid Rs. %d. Updated due: Rs. %d\n",
           flat_numbers[index], owner_names[index], amount, dues[index]);
}

/*
 * Demonstrates lack of data protection:
 * Takes NO parameters, yet reaches the global array 'dues' directly
 * and wipes every flat's maintenance due to 0.
 */
void bad_discount(void) {
    for (int i = 0; i < NUM_FLATS; i++) {
        dues[i] = 0;
    }
    printf("\nbad_discount() ran with NO parameters and set ALL dues to 0!\n");
}

int main(void) {
    printf("=== Society Maintenance Register (Procedural C) ===\n");

    /* 1. Initial register before any changes */
    printf("\n[1] Initial register (before any changes):");
    show_all();

    /* 2. Normal payment using pay_due() once */
    pay_due(1, 500);

    /* 3. Register before bad_discount() and direct corruption */
    printf("\n[2] Register after valid payment (before bad_discount and direct edit):");
    show_all();

    /* 4. Unprotected global access via a zero-parameter function */
    bad_discount();
    printf("\n[3] Register after bad_discount():");
    show_all();

    /* 5. Direct unauthorized modification inside main() */
    dues[2] = -999;
    printf("\nDirect edit in main(): dues[2] = -999;\n");
    printf("\n[4] Register after setting dues[2] = -999:");
    show_all();

    printf("\nConclusion: Nothing protected the global arrays from invalid changes.\n");
    return 0;
}
