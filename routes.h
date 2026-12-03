// routes.h - MEMBER 4: finding routes with recursion
#pragma once
#include "data.h"

// Prints a route like: Swabi -> Islamabad -> Lahore
void printPath(int path[], int len) {
    for (int i = 0; i <= len; i++) {
        cout << city[path[i]];
        if (i < len) cout << " -> ";
    }
}

// Tries EVERY route from cur to dest and remembers the shortest one.
// bestCost, bestLen and count are references (&), so the caller sees the changes.
void findRoutes(int cur, int dest, bool visited[], int path[], int len, int cost,
                int &bestCost, int bestPath[], int &bestLen, int &count) {
    path[len] = cur;                       // add this city to the current route

    if (cur == dest) {                     // reached the goal: one full route found
        count++;
        cout << "  Route " << count << ": ";
        printPath(path, len);
        cout << " (" << cost << " km)\n";
        if (cost < bestCost) {             // is it the shortest so far?
            bestCost = cost;
            bestLen = len;
            for (int i = 0; i <= len; i++)
                bestPath[i] = path[i];
        }
        return;
    }

    visited[cur] = true;                   // do not come back to this city
    for (int next = 0; next < N; next++) {
        if (dist[cur][next] > 0 && !visited[next]) {
            findRoutes(next, dest, visited, path, len + 1, cost + dist[cur][next],
                       bestCost, bestPath, bestLen, count);   // go deeper
        }
    }
    visited[cur] = false;                  // backtrack: let other routes use this city
}
