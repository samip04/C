#include <stdio.h>
#include <math.h>
#include <windows.h> // For Sleep(), system(), and console functions

#define PI 3.14159265

typedef struct {
    float x, y, z;
} Point3D;

// Rotate around X-axis
Point3D rotateX(Point3D p, float angle) {
    Point3D r;
    float rad = angle * (PI / 180);
    r.x = p.x;
    r.y = p.y * cos(rad) - p.z * sin(rad);
    r.z = p.y * sin(rad) + p.z * cos(rad);
    return r;
}

// Rotate around Y-axis
Point3D rotateY(Point3D p, float angle) {
    Point3D r;
    float rad = angle * (PI / 180);
    r.x = p.x * cos(rad) + p.z * sin(rad);
    r.y = p.y;
    r.z = -p.x * sin(rad) + p.z * cos(rad);
    return r;
}

// Rotate around Z-axis
Point3D rotateZ(Point3D p, float angle) {
    Point3D r;
    float rad = angle * (PI / 180);
    r.x = p.x * cos(rad) - p.y * sin(rad);
    r.y = p.x * sin(rad) + p.y * cos(rad);
    r.z = p.z;
    return r;
}

// Move cursor to top-left corner
void resetCursor() {
    COORD cursorPosition;
    cursorPosition.X = 0;
    cursorPosition.Y = 0;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPosition);
}

// Draw points in 2D projection
void drawCube(Point3D cube[]) {
    char screen[25][80]; // 25 rows, 80 columns (console size)
    int y, x, i;

    // Fill screen with spaces
    for (y = 0; y < 25; y++) {
        for (x = 0; x < 80; x++) {
            screen[y][x] = ' ';
        }
    }

    // Plot cube points
    for (i = 0; i < 8; i++) {
        int screenX = (int)(cube[i].x * 10 + 40); // Scale and center
        int screenY = (int)(cube[i].y * 5 + 12);

        if (screenX >= 0 && screenX < 80 && screenY >= 0 && screenY < 25) {
            screen[screenY][screenX] = 'O'; // Mark point
        }
    }

    // Draw the screen
    for (y = 0; y < 25; y++) {
        for (x = 0; x < 80; x++) {
            printf("%c", screen[y][x]);
        }
        printf("\n");
    }
}

int main() {
    Point3D cube[8] = {
        {-1, -1, -1},
        { 1, -1, -1},
        { 1,  1, -1},
        {-1,  1, -1},
        {-1, -1,  1},
        { 1, -1,  1},
        { 1,  1,  1},
        {-1,  1,  1}
    };

    float angleX = 0, angleY = 0, angleZ = 0;
    int i;

    // Set console buffer size
    system("mode con: cols=80 lines=25");

    while (1) {
        Point3D rotatedCube[8];

        // Rotate each point
        for (i = 0; i < 8; i++) {
            rotatedCube[i] = rotateX(cube[i], angleX);
            rotatedCube[i] = rotateY(rotatedCube[i], angleY);
            rotatedCube[i] = rotateZ(rotatedCube[i], angleZ);
        }

        resetCursor(); // Move cursor to top-left
        drawCube(rotatedCube);

        Sleep(100); // Pause for 100 milliseconds

        angleX += 2;
        angleY += 2;
        angleZ += 1;
    }

    return 0;
}
