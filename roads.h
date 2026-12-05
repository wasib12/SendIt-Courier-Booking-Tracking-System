// roadsh -: cities and road distances
#pragma once
#include "data.h"

// Saves road in both directions simultaneously
void setRoad(int a, int b, int km) {
    dist[a][b] = km;
    dist[b][a] = km;
}

// Default roads (approximate km, check on Google Maps and write the source in your report).
void setupRoads() {
    setRoad(0, 1, 120);   // Islamabad - Abbottabad
    setRoad(0, 2, 130);   // Islamabad - Swabi
    setRoad(0, 3, 170);   // Islamabad - Peshawar
    setRoad(0, 6, 375);   // Islamabad - Lahore
    setRoad(2, 3, 90);    // Swabi - Peshawar
    setRoad(3, 6, 490);   // Peshawar - Lahore
    setRoad(4, 6, 1210);  // Karachi - Lahore
    setRoad(4, 5, 690);   // Karachi - Quetta
}

// Writes the whole 2D table to roads.txt file
void saveRoads() {
    ofstream file("roads.txt");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            file << dist[i][j] << " ";
        file << "\n";
    }
}

// Reads roads.txt. If the file does not exist yet, use the default roads.
void loadRoads() {
    ifstream file("roads.txt");
    if (!file) {
        setupRoads();
        saveRoads();
        return;
    }
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            file >> dist[i][j];
}

// Prints the cities numbered from 1.
void showCities() {
    for (int i = 0; i < N; i++)
        cout << "  " << i + 1 << ". " << city[i] << "\n";
}

// Prints every direct road once.seprately
void showRoads() {
    cout << "\nDirect roads:\n";
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++)      // j > i so each road prints once
            if (dist[i][j] > 0)
                cout << "  " << city[i] << " - " << city[j] << ": " << dist[i][j] << " km\n";
}

// if u want to change the route: change a road distance (0 removes the road).
void changeRoad() {
    showCities();
    int a = readInt("First city: ", 1, N) - 1;
    int b = readInt("Second city: ", 1, N) - 1;
    if (a == b) {
        cout << "Choose two different cities.\n";
        return;
    }
    int km = readInt("New distance in km (0 = no road): ", 0, 5000);
    setRoad(a, b, km);
    saveRoads();
    cout << "Road updated.\n";
}
