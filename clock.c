#include <stdio.h>
#include <time.h>
#include <unistd.h>

void display_clock(int hour, int min, int sec) {
    printf("\e[1;1H\e[2J"); // Clear the screen

    printf("\n\n");
    printf("        12\n");
    printf("     11    1\n");
    printf("   10        2\n");
    printf(" 9            3\n");
    printf("   8        4\n");
    printf("     7    5\n");
    printf("        6\n\n");

    printf("Time: %02d:%02d:%02d\n", hour, min, sec);
}

int main() {
    while (1) {
        time_t rawtime;
        struct tm * timeinfo;

        time(&rawtime);
        timeinfo = localtime(&rawtime);

        display_clock(timeinfo->tm_hour % 12, timeinfo->tm_min, timeinfo->tm_sec);

        sleep(1);
    }

    return 0;
}
