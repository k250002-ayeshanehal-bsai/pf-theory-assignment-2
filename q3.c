#include <stdio.h>

#define rows 3
#define columns 3

#define powerbit 0
#define overloadbit 1
#define maintenancebit 2

//function of choice 1 which is to update sector status:
void updateSector(int powergrid[rows][columns], int row, int col, int bit, int value) {
    if (value == 1) {
        powergrid[row][col] |= (1 << bit);  // Take whatever is currently in grid[row][col], and turn on the bit at position bit
    } else {
        powergrid[row][col] &= ~(1 << bit); // Take the value in grid[row][col], and make sure the bit at position bit is turned off (0). Leave other bits unchanged
    }
    printf("Sector status of grid location [%d][%d] is updated. Current Value is : %d\n", row, col, powergrid[row][col]);
}

//function to find query of sector:
void queryofsector(int powergrid[rows][columns], int row, int col) {
    int status = powergrid[row][col];

    printf("\n--- Sector [%d][%d] Status ---\n", row, col);
    printf("Decimal value: %d\n", status);
    printf("Power: %s\n", (status & (1 << powerbit)) ? "ON" : "OFF");
    printf("Overload: %s\n", (status & (1 << overloadbit)) ? "OVERLOADED" : "NORMAL");
    printf("Maintenance: %s\n", (status & (1 << maintenancebit)) ? "REQUIRED" : "NOT REQUIRED");
}

//function to run process of system diagnostics:
void runsystemdiagnostic(int powergrid[rows][columns]) {
    int overloadcounter = 0, maintenancecounter = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (powergrid[i][j] & (1 << overloadbit))
                overloadcounter = overloadcounter + 1;
            if (powergrid[i][j] & (1 << maintenancebit))
                maintenancecounter = maintenancecounter + 1;
        }
    }

    printf("\n----- System Diagnostic Report -----\n");
    printf("Total sectors in the grid: %d\n", rows * columns);
    printf("Overloaded sectors in the grid are: %d\n", overloadcounter);
    printf("Maintenance required for sectors in the grid: %d\n", maintenancecounter);
    printf("------------------------------------\n");
}

int main() {
    int powergrid[rows][columns] = {0};
    int userchoice, row, col, bit, value;

    printf("-----This is IESCO's Power Grid Monitoring System-----\n");

    while (1) { // while 1 shows that the loop will keep running until break or return statement occurs;
        printf("\n---Menu Options---\n");
        printf("Enter 1 to update sector status:\n");
        printf("Enter 2 to find query of sector status:\n");
        printf("Enter 3 to run the process of system diagnostics:\n");
        printf("Enter 4 to exit the system:\n");
        printf("Now enter your choice of task: ");
        scanf("%d", &userchoice);

        if (userchoice == 4) {
            printf("Command to exit the system being executed.\n");
            break;
        }

        switch (userchoice) {
        case 1:
            printf("Enter the specific coordinates of row and col for updating sector status:\n");
            scanf("%d %d", &row, &col);

            if (row < 0 || row >= rows || col < 0 || col >= columns) {
                printf("Invalid coordinates!\n");
                break;
            }

            printf("Selecting which status of bit to update:\n");
            printf("0 - Power Status (On/Off)\n");
            printf("1 - Overload Warning\n");
            printf("2 - Maintenance Required\n");
            printf("Enter bit number: ");
            scanf("%d", &bit);

            printf("Enter value (1 = Set / 0 = Clear): ");
            scanf("%d", &value);

            updateSector(powergrid, row, col, bit, value);
            break;

        case 2:
            printf("Enter the specific coordinates of row and col for querying sector status:\n");
            scanf("%d %d", &row, &col);

            if (row < 0 || row >= rows || col < 0 || col >= columns) {
                printf("Invalid coordinates!\n");
                break;
            }

            queryofsector(powergrid, row, col);
            break;

        case 3:
            runsystemdiagnostic(powergrid);
            break;

        default:
            printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
