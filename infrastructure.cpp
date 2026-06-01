/*
 * Ministry of Infrastructure - Rwanda Road Network Management System
 * -----------------------------------------------------------------
 * A console application to manage cities and the roads (with budgets)
 * that connect Rwanda's capital to its secondary cities.
 *
 * Data model:
 *   - cities : list of city names (index 1..N shown to the user)
 *   - roads  : NxN adjacency matrix, 1 = road exists, 0 = no road
 *   - budget : NxN adjacency matrix, budget (in Billion RWF) per road
 *
 * Checks enforced:
 *   1. A city is recorded only once (no duplicate names).
 *   2. A budget can only be added if a road exists between the 2 cities.
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// ---------- Global data structures ----------
vector<string> cities;                 // cities[i] -> name of city with index (i+1)
vector<vector<int> >    roads;          // adjacency matrix for roads (0/1)
vector<vector<double> > budget;         // adjacency matrix for budgets

// ---------- Helper functions ----------

// Clear the input buffer after a bad read or after reading a number,
// so the next getline() works correctly.
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Return the index (0-based) of a city by name, or -1 if not found.
int findCityByName(const string& name) {
    for (size_t i = 0; i < cities.size(); i++) {
        if (cities[i] == name) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Grow the road & budget matrices to match the current number of cities.
void resizeMatrices() {
    size_t n = cities.size();
    roads.resize(n);
    budget.resize(n);
    for (size_t i = 0; i < n; i++) {
        roads[i].resize(n, 0);
        budget[i].resize(n, 0.0);
    }
}

// ---------- File saving (TASK 3) ----------

// Save all cities to cities.txt: two columns -> Index  City_Name
void saveCities() {
    ofstream file("cities.txt");
    if (!file) {
        cout << "Error: could not open cities.txt for writing.\n";
        return;
    }
    file << "Index City_Name\n";
    for (size_t i = 0; i < cities.size(); i++) {
        file << (i + 1) << " " << cities[i] << "\n";
    }
    file.close();
}

// Save all roads to roads.txt: columns -> Nbr  Road  Budget
void saveRoads() {
    ofstream file("roads.txt");
    if (!file) {
        cout << "Error: could not open roads.txt for writing.\n";
        return;
    }
    file << "Nbr Road Budget\n";
    int count = 1;
    // Only print the upper triangle so each road appears once.
    for (size_t i = 0; i < roads.size(); i++) {
        for (size_t j = i + 1; j < roads.size(); j++) {
            if (roads[i][j] == 1) {
                file << count << ". "
                     << cities[i] << "-" << cities[j] << " "
                     << budget[i][j] << "\n";
                count++;
            }
        }
    }
    file.close();
}

// ---------- MENU 1: Add new city(ies) ----------
void addCities() {
    int n;
    cout << "Enter the number of cities to add: ";
    if (!(cin >> n) || n <= 0) {
        cout << "Invalid number.\n";
        clearInput();
        return;
    }
    clearInput();

    for (int k = 1; k <= n; k++) {
        string name;
        cout << "Enter the name for city " << k << ": ";
        getline(cin, name);

        // CHECK 1: a city must be recorded only once.
        if (findCityByName(name) != -1) {
            cout << "City \"" << name << "\" already exists. Skipped.\n";
            continue;
        }
        cities.push_back(name);
        resizeMatrices();
    }
    saveCities();
    cout << "City(ies) added successfully.\n";
}

// ---------- MENU 2: Add roads between cities ----------
void addRoad() {
    string c1, c2;
    cout << "Enter the name of the first city : ";
    getline(cin, c1);
    cout << "Enter the name of the second city : ";
    getline(cin, c2);

    int i = findCityByName(c1);
    int j = findCityByName(c2);

    if (i == -1 || j == -1) {
        cout << "One or both cities were not found.\n";
        return;
    }
    if (i == j) {
        cout << "Cannot add a road from a city to itself.\n";
        return;
    }

    roads[i][j] = 1;
    roads[j][i] = 1;          // undirected road
    saveRoads();
    cout << "Road added successfully between " << c1 << " and " << c2 << "\n";
}

// ---------- MENU 3: Add the budget for roads ----------
void addBudget() {
    string c1, c2;
    cout << "Enter the name of the first city: ";
    getline(cin, c1);
    cout << "Enter the name of the second city: ";
    getline(cin, c2);

    int i = findCityByName(c1);
    int j = findCityByName(c2);

    if (i == -1 || j == -1) {
        cout << "One or both cities were not found.\n";
        return;
    }

    // CHECK 2: no road -> no budget.
    if (roads[i][j] != 1) {
        cout << "No road exists between " << c1 << " and " << c2
             << ". Cannot add a budget.\n";
        return;
    }

    double amount;
    cout << "Enter the budget for the road: ";
    if (!(cin >> amount) || amount < 0) {
        cout << "Invalid budget.\n";
        clearInput();
        return;
    }
    clearInput();

    budget[i][j] = amount;
    budget[j][i] = amount;
    saveRoads();
    cout << "Budget added successfully for the road between "
         << c1 << " and " << c2 << "\n";
}

// ---------- MENU 4: Edit a city ----------
void editCity() {
    int idx;
    cout << "Enter the index of the city to edit: ";
    if (!(cin >> idx)) {
        cout << "Invalid index.\n";
        clearInput();
        return;
    }
    clearInput();

    if (idx < 1 || idx > static_cast<int>(cities.size())) {
        cout << "Invalid index. No such city.\n";
        return;
    }

    string newName;
    cout << "Enter the new name for city: ";
    getline(cin, newName);

    // Keep the "recorded once" rule when renaming.
    int existing = findCityByName(newName);
    if (existing != -1 && existing != idx - 1) {
        cout << "Another city already has that name. Edit cancelled.\n";
        return;
    }

    cities[idx - 1] = newName;
    saveCities();
    saveRoads();   // road labels in the file depend on city names
    cout << "City updated successfully\n";
}

// ---------- MENU 5: Search for a city using its index ----------
void searchCity() {
    int idx;
    cout << "Enter the index of the city to search: ";
    if (!(cin >> idx)) {
        cout << "Invalid index.\n";
        clearInput();
        return;
    }
    clearInput();

    if (idx < 1 || idx > static_cast<int>(cities.size())) {
        cout << "City not found.\n";
        return;
    }
    cout << "City " << idx << " is: " << cities[idx - 1] << "\n";
}

// ---------- MENU 6: Display cities ----------
void displayCities() {
    if (cities.empty()) {
        cout << "No cities recorded yet.\n";
        return;
    }
    cout << "Cities:\n";
    for (size_t i = 0; i < cities.size(); i++) {
        cout << (i + 1) << ". " << cities[i] << "\n";
    }
}

// ---------- MENU 7: Display roads (adjacency matrix) ----------
void displayRoads() {
    if (cities.empty()) {
        cout << "No cities recorded yet.\n";
        return;
    }
    displayCities();
    cout << "\nRoads adjacency matrix:\n";
    for (size_t i = 0; i < roads.size(); i++) {
        for (size_t j = 0; j < roads.size(); j++) {
            cout << roads[i][j];
            if (j + 1 < roads.size()) cout << " ";
        }
        cout << "\n";
    }
}

// ---------- MENU 8: Display all recorded data ----------
void displayAll() {
    if (cities.empty()) {
        cout << "No cities recorded yet.\n";
        return;
    }
    displayRoads();
    cout << "\nBudget adjacency matrix:\n";
    cout << fixed << setprecision(1);
    for (size_t i = 0; i < budget.size(); i++) {
        for (size_t j = 0; j < budget.size(); j++) {
            cout << budget[i][j];
            if (j + 1 < budget.size()) cout << " ";
        }
        cout << "\n";
    }
}

// ---------- Main menu loop ----------
void showMenu() {
    cout << "\n========== Ministry of Infrastructure ==========\n";
    cout << "1. Add new city(ies)\n";
    cout << "2. Add roads between cities\n";
    cout << "3. Add the budget for roads\n";
    cout << "4. Edit city\n";
    cout << "5. Search for a city using its index\n";
    cout << "6. Display cities\n";
    cout << "7. Display roads\n";
    cout << "8. Display recorded data on console\n";
    cout << "9. Exit\n";
    cout << "Enter your choice : ";
}

int main() {
    int choice = 0;

    do {
        showMenu();
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number 1-9.\n";
            clearInput();
            continue;
        }
        clearInput();   // consume the newline before any getline()

        switch (choice) {
            case 1: addCities();     break;
            case 2: addRoad();       break;
            case 3: addBudget();     break;
            case 4: editCity();      break;
            case 5: searchCity();    break;
            case 6: displayCities(); break;
            case 7: displayRoads();  break;
            case 8: displayAll();    break;
            case 9: cout << "Exiting the program. Goodbye!\n"; break;
            default: cout << "Invalid choice. Please select 1-9.\n";
        }
    } while (choice != 9);

    return 0;
}
