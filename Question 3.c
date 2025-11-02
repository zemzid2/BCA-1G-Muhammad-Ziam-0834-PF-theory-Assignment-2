#include <stdio.h>

void updateSectorStatus(int totalRows, int totalCols, int grid[totalRows][totalCols]);
void querySectorStatus(int totalRows, int totalCols, int grid[totalRows][totalCols]);
void runSystemDiagnostic(int totalRows, int totalCols, int grid[totalRows][totalCols]);
void displayMenu();

int main() {
    int totalRows, totalCols;
    printf("Enter number of rows and columns for the grid: ");
    scanf("%d %d", &totalRows, &totalCols);

    int grid[totalRows][totalCols];
    for (int r = 0; r < totalRows; r++) {
        for (int c = 0; c < totalCols; c++) {
            grid[r][c] = 0;
        }
    }

    int choice;
    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                updateSectorStatus(totalRows, totalCols, grid);
                break;
            case 2:
                querySectorStatus(totalRows, totalCols, grid);
                break;
            case 3:
                runSystemDiagnostic(totalRows, totalCols, grid);
                break;
            case 4:
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

void displayMenu() {
    printf("\n=== IESCO Power Grid Monitoring System ===\n");
    printf("1. Update Sector Status\n");
    printf("2. Query Sector Status\n");
    printf("3. Run System Diagnostic\n");
    printf("4. Exit\n");
    printf("==========================================\n");
}

void updateSectorStatus(int totalRows, int totalCols, int grid[totalRows][totalCols]) {
    int row, col, flagBit, flagValue;
    printf("Enter sector coordinates (row col): ");
    scanf("%d %d", &row, &col);

    if (row < 0 || row >= totalRows || col < 0 || col >= totalCols) {
        printf("Invalid coordinates.\n");
        return;
    }

    printf("Select flag to modify:\n");
    printf("0 - Power Status (1=ON, 0=OFF)\n");
    printf("1 - Overload Warning (1=Overloaded, 0=Normal)\n");
    printf("2 - Maintenance Required (1=Yes, 0=No)\n");
    printf("Enter bit index: ");
    scanf("%d", &flagBit);
    printf("Enter value (1=Set, 0=Clear): ");
    scanf("%d", &flagValue);

    if (flagValue == 1)
        grid[row][col] |= (1 << flagBit);
    else
        grid[row][col] &= ~(1 << flagBit);

    printf("Sector (%d,%d) updated successfully.\n", row, col);
}

void querySectorStatus(int totalRows, int totalCols, int grid[totalRows][totalCols]) {
    int row, col;
    printf("Enter sector coordinates (row col): ");
    scanf("%d %d", &row, &col);

    if (row < 0 || row >= totalRows || col < 0 || col >= totalCols) {
        printf("Invalid coordinates.\n");
        return;
    }

    int status = grid[row][col];
    printf("\nSector (%d,%d) Status:\n", row, col);
    printf("Power Status: %s\n", (status & (1 << 0)) ? "ON" : "OFF");
    printf("Overload Warning: %s\n", (status & (1 << 1)) ? "OVERLOADED" : "NORMAL");
    printf("Maintenance Required: %s\n", (status & (1 << 2)) ? "YES" : "NO");
}

void runSystemDiagnostic(int totalRows, int totalCols, int grid[totalRows][totalCols]) {
    int overloadedCount = 0;
    int maintenanceCount = 0;

    for (int r = 0; r < totalRows; r++) {
        for (int c = 0; c < totalCols; c++) {
            if (grid[r][c] & (1 << 1))
                overloadedCount++;
            if (grid[r][c] & (1 << 2))
                maintenanceCount++;
        }
    }

    printf("\n=== System Diagnostic Report ===\n");
    printf("Total sectors overloaded: %d\n", overloadedCount);
    printf("Total sectors requiring maintenance: %d\n", maintenanceCount);
    printf("================================\n");
}
