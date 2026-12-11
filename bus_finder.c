/*
 * Campus Bus Route and Fare Finder
 * --------------------------------
 * - Stores bus stops and the fare between them (per route segment).
 * - User picks a start stop and an end stop.
 * - Program shows the fare and the stops on the way.
 * - Level up: if no direct bus exists, finds a route with ONE change of bus.
 *
 * Compile :  gcc bus_finder.c -o bus_finder
 * Run     :  ./bus_finder        (Windows: bus_finder.exe)
 */

#include <stdio.h>
#include <string.h>

#define MAX_STOPS_PER_ROUTE 10
#define NUM_STOPS 9
#define NUM_ROUTES 3

/* ---------- DATA ---------- */

/* All bus stops in the campus (index = stop number - 1) */
const char *stopNames[NUM_STOPS] = {
    "Main Gate",        /* 0 */
    "Library",          /* 1 */
    "Admin Block",      /* 2 */
    "Engineering Block",/* 3 */
    "Hostel",           /* 4 */
    "Sports Complex",   /* 5 */
    "Canteen",          /* 6 */
    "Medical Center",   /* 7 */
    "Parking"           /* 8 */
};

typedef struct {
    char name[30];
    int count;                          /* number of stops on this route */
    int stops[MAX_STOPS_PER_ROUTE];     /* stop indices in order */
    int fare[MAX_STOPS_PER_ROUTE];      /* fare[i] = fare from stops[i] to stops[i+1] */
} Route;

Route routes[NUM_ROUTES] = {
    { "Bus 1 (Red)",   5, {0, 1, 2, 3, 4},    {5, 5, 5, 5} },
    { "Bus 2 (Blue)",  4, {4, 5, 6, 7},       {5, 5, 10}   },
    { "Bus 3 (Green)", 4, {1, 6, 8, 0},       {10, 5, 5}   }
};

/* ---------- HELPER FUNCTIONS ---------- */

/* Position of a stop on a route, or -1 if the route doesn't pass it */
int positionOnRoute(const Route *r, int stop) {
    for (int i = 0; i < r->count; i++)
        if (r->stops[i] == stop) return i;
    return -1;
}

/* Fare between two positions on the same route */
int fareBetween(const Route *r, int posA, int posB) {
    int from = posA < posB ? posA : posB;
    int to   = posA < posB ? posB : posA;
    int total = 0;
    for (int i = from; i < to; i++) total += r->fare[i];
    return total;
}

/* Print the stops from posA to posB on a route (either direction) */
void printStops(const Route *r, int posA, int posB) {
    int step = (posA <= posB) ? 1 : -1;
    for (int i = posA; ; i += step) {
        printf("%s", stopNames[r->stops[i]]);
        if (i == posB) break;
        printf(" -> ");
    }
    printf("\n");
}

void showStops(void) {
    printf("\n---- Bus Stops ----\n");
    for (int i = 0; i < NUM_STOPS; i++)
        printf("  %d. %s\n", i + 1, stopNames[i]);
}

void showRoutes(void) {
    printf("\n---- Bus Routes ----\n");
    for (int r = 0; r < NUM_ROUTES; r++) {
        printf("  %s: ", routes[r].name);
        for (int i = 0; i < routes[r].count; i++) {
            printf("%s", stopNames[routes[r].stops[i]]);
            if (i < routes[r].count - 1)
                printf(" -(Rs.%d)-> ", routes[r].fare[i]);
        }
        printf("\n");
    }
}

/* Read a valid stop number from the user; returns stop index (0-based) */
int readStop(const char *prompt) {
    int n;
    while (1) {
        printf("%s (1-%d): ", prompt, NUM_STOPS);
        if (scanf("%d", &n) != 1) {
            while (getchar() != '\n');      /* clear bad input */
            printf("Please enter a number.\n");
            continue;
        }
        if (n >= 1 && n <= NUM_STOPS) return n - 1;
        printf("Invalid stop number. Try again.\n");
    }
}

/* ---------- ROUTE FINDING ---------- */

/* Direct bus: returns 1 if found and prints it */
int findDirect(int start, int end) {
    int bestRoute = -1, bestFare = 0;

    for (int r = 0; r < NUM_ROUTES; r++) {
        int a = positionOnRoute(&routes[r], start);
        int b = positionOnRoute(&routes[r], end);
        if (a == -1 || b == -1) continue;
        int f = fareBetween(&routes[r], a, b);
        if (bestRoute == -1 || f < bestFare) {
            bestRoute = r;
            bestFare = f;
        }
    }

    if (bestRoute == -1) return 0;

    int a = positionOnRoute(&routes[bestRoute], start);
    int b = positionOnRoute(&routes[bestRoute], end);
    printf("\nDirect bus found!\n");
    printf("Bus  : %s\n", routes[bestRoute].name);
    printf("Path : ");
    printStops(&routes[bestRoute], a, b);
    printf("Fare : Rs. %d\n", bestFare);
    return 1;
}

/* One change of bus: returns 1 if found and prints it */
int findOneChange(int start, int end) {
    int bestR1 = -1, bestR2 = -1, bestChange = -1, bestFare = 0;

    for (int r1 = 0; r1 < NUM_ROUTES; r1++) {
        int s = positionOnRoute(&routes[r1], start);
        if (s == -1) continue;

        for (int r2 = 0; r2 < NUM_ROUTES; r2++) {
            if (r1 == r2) continue;
            int e = positionOnRoute(&routes[r2], end);
            if (e == -1) continue;

            /* try every stop of r1 as the changing stop */
            for (int i = 0; i < routes[r1].count; i++) {
                int change = routes[r1].stops[i];
                int c2 = positionOnRoute(&routes[r2], change);
                if (c2 == -1) continue;

                int f = fareBetween(&routes[r1], s, i) +
                        fareBetween(&routes[r2], c2, e);
                if (bestR1 == -1 || f < bestFare) {
                    bestR1 = r1; bestR2 = r2;
                    bestChange = change; bestFare = f;
                }
            }
        }
    }

    if (bestR1 == -1) return 0;

    int s  = positionOnRoute(&routes[bestR1], start);
    int c1 = positionOnRoute(&routes[bestR1], bestChange);
    int c2 = positionOnRoute(&routes[bestR2], bestChange);
    int e  = positionOnRoute(&routes[bestR2], end);

    printf("\nNo direct bus. Route with ONE change found!\n");
    printf("Step 1: Take %s\n        ", routes[bestR1].name);
    printStops(&routes[bestR1], s, c1);
    printf("Change at: %s\n", stopNames[bestChange]);
    printf("Step 2: Take %s\n        ", routes[bestR2].name);
    printStops(&routes[bestR2], c2, e);
    printf("Total fare: Rs. %d\n", bestFare);
    return 1;
}

/* ---------- MAIN ---------- */

int main(void) {
    int choice;

    printf("=====================================\n");
    printf("   CAMPUS BUS ROUTE AND FARE FINDER\n");
    printf("=====================================\n");

    while (1) {
        printf("\n1. Show all bus stops\n");
        printf("2. Show all bus routes and fares\n");
        printf("3. Find route and fare\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Please enter a valid number.\n");
            continue;
        }

        if (choice == 1) {
            showStops();
        } else if (choice == 2) {
            showRoutes();
        } else if (choice == 3) {
            showStops();
            int start = readStop("\nEnter START stop");
            int end   = readStop("Enter END stop");

            if (start == end) {
                printf("\nStart and end stops are the same. Fare: Rs. 0\n");
            } else if (!findDirect(start, end) && !findOneChange(start, end)) {
                printf("\nSorry, no route found (even with one change).\n");
            }
        } else if (choice == 4) {
            printf("Thank you! Bye.\n");
            break;
        } else {
            printf("Invalid choice. Try again.\n");
        }
    }
    return 0;
}
