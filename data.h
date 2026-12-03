#pragma once
#include <fstream>
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int N = 7;             // number of cities
const int MAX_PARCELS = 100; // most parcels we can store
const int MAX_USERS = 30;    // most users we can sto


// City names. Index 0 = Islamabad ... index 6 = Lahore
string city[N] = {"Islamabad", "Abbottabad", "Swabi", "Peshawar",
                  "Karachi", "Quetta", "Lahore"};

// dist[a][b] = road distance in km between city a and city b. 0 = no direct road.
int dist[N][N] = {0};


// Parcels are stored in parallel arrays: index i in every array is the SAME parcel.
int    parcelId[MAX_PARCELS];
string parcelOwner[MAX_PARCELS];   // username of the customer
int    parcelFrom[MAX_PARCELS];    // city index
int    parcelTo[MAX_PARCELS];      // city index
float  parcelWeight[MAX_PARCELS];  // kg
int    parcelKm[MAX_PARCELS];      // distance of the cheapest route
float  parcelFee[MAX_PARCELS];     // rupees
int    parcelStatus[MAX_PARCELS];  // 0 = Booked, 1 = In transit, 2 = Delivered
int    parcelCount = 0;
int    nextId = 1001;

// Users: role 1 = Admin, 2 = Dispatcher, 3 = Customer
string userName[MAX_USERS];
string userPass[MAX_USERS];
int    userRole[MAX_USERS];
int    userCount = 0;

// Asks for a whole number between low and high. Keeps asking until it is valid.
int readInt(string message, int low, int high) {
    int x;
    while (true) {
        cout << message;
        cin >> x;
        if (cin.fail()) {              // user typed letters
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a number.\n";
        } else if (x < low || x > high) {
            cout << "Enter a number from " << low << " to " << high << ".\n";
        } else {
            return x;
        }
    }
}

// Asks for a positive decimal number (used for weight).
float readFloat(string message) {
    float x;
    while (true) {
        cout << message;
        cin >> x;
        if (cin.fail() || x <= 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a number bigger than 0.\n";
        } else {
            return x;
        }
    }
}