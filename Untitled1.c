#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>2


int main() {
    printf("\033[2J\033[?25l"); // Clear screen and hide cursor

    srand(time(NULL));

    int tx = 30, ty = 3;
    int cx = 10, cy = 10;

    while (1) {
        printf("\033[H\033[1;31m");
        printf("[ DRONE TARGET ACQUISITION ]\n\n");

        for (int y = 0; y <= 12; y++) {
            printf(" ");
            for (int x = 0; x <= 40; x++) {

                if (x == tx && y == ty)
                    printf("\033[1;31mX");
                else if (x == cx || y == cy)
                    printf("\033[1;32m+");
                else
                    printf("\033[0m.");

            }
            printf("\n");
        }

        // Move crosshair toward target
        if (cx < tx)
            cx++;
        else if (cx > tx)
            cx--;

        if (cy < ty)
            cy++;
        else if (cy > ty)
            cy--;

        // Move target randomly
        if (rand() % 4 == 0) {
            tx += rand() % 5 - 2;
            ty += rand() % 5 - 2;
        }

        // Keep target inside screen
        if (tx < 5) tx = 5;
        if (tx > 35) tx = 35;
        if (ty < 2) ty = 2;
        if (ty > 10) ty = 10;

        if (cx == tx && cy == ty)
            printf("\n\033[1;33m> TARGET LOCKED. READY TO FIRE.\n");
        else
            printf("\n\033[1;33m> TRACKING EVASIVE MANEUVERS...\n");

        usleep(80000);
    }

    return 0;
}
