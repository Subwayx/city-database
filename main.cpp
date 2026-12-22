#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <map>
#include <fstream>
#include <sstream>

using namespace std;
using namespace std::chrono;

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

class City {
public:
    string name;
    double x;
    double y;
    int population;
    string country;

    City(string n, double xCoord, double yCoord, int pop = 0, string ctry = "Unknown") {
        name = toLower(n);
        x = xCoord;
        y = yCoord;
        population = pop;
        country = ctry;
    }

    // Calculate distance to another city
    double distanceTo(const City& other) const {
        return sqrt(pow(x - other.x, 2) + pow(y - other.y, 2));
    }

    void display() const {
        cout << "City: " << name
             << " | Coords: (" << x << ", " << y << ")"
             << " | Population: " << population
             << " | Country: " << country << endl;
    }
};

class ArrayCityDB {
private:
    vector<City> cities;

public:
    bool insertCity(const City& c) {
        for (vector<City>::iterator it = cities.begin(); it != cities.end(); ++it) {
            if (it->name == c.name)
                return false;
        }
        cities.push_back(c);
        return true;
    }

    bool deleteByName(const string& name) {
        for (vector<City>::iterator it = cities.begin(); it != cities.end(); ++it) {
            if (it->name == name) {
                cities.erase(it);
                return true;
            }
        }
        return false;
    }

    int deleteByCoordinates(double x, double y) {
        int count = 0;
        for (vector<City>::iterator it = cities.begin(); it != cities.end();) {
            if (it->x == x && it->y == y) {
                it = cities.erase(it);
                count++;
            } else {
                ++it;
            }
        }
        return count;
    }

    City* searchByName(const string& name) {
        for (vector<City>::iterator it = cities.begin(); it != cities.end(); ++it) {
            if (it->name == name)
                return &(*it);
        }
        return NULL;
    }

    vector<City> searchByCoordinates(double x, double y) {
        vector<City> result;
        for (vector<City>::iterator it = cities.begin(); it != cities.end(); ++it) {
            if (it->x == x && it->y == y)
                result.push_back(*it);
        }
        return result;
    }

    // NEW FEATURE: Find cities within a radius
    vector<City> findCitiesInRadius(double centerX, double centerY, double radius) {
        vector<City> result;
        City center("center", centerX, centerY);
        for (vector<City>::iterator it = cities.begin(); it != cities.end(); ++it) {
            if (it->distanceTo(center) <= radius) {
                result.push_back(*it);
            }
        }
        return result;
    }

    // NEW FEATURE: Find nearest city to a point
    City* findNearestCity(double x, double y) {
        if (cities.empty()) return NULL;
        
        City point("point", x, y);
        City* nearest = &cities[0];
        double minDist = nearest->distanceTo(point);

        for (size_t i = 1; i < cities.size(); i++) {
            double dist = cities[i].distanceTo(point);
            if (dist < minDist) {
                minDist = dist;
                nearest = &cities[i];
            }
        }
        return nearest;
    }

    // NEW FEATURE: Get cities sorted by population
    vector<City> getCitiesByPopulation(bool descending = true) {
        vector<City> sorted = cities;
        if (descending) {
            sort(sorted.begin(), sorted.end(),
                [](const City& a, const City& b) { return a.population > b.population; });
        } else {
            sort(sorted.begin(), sorted.end(),
                [](const City& a, const City& b) { return a.population < b.population; });
        }
        return sorted;
    }

    // NEW FEATURE: Get statistics
    void displayStatistics() {
        if (cities.empty()) {
            cout << "No cities in database.\n";
            return;
        }

        int totalPop = 0;
        map<string, int> countryCount;
        
        for (vector<City>::iterator it = cities.begin(); it != cities.end(); ++it) {
            totalPop += it->population;
            countryCount[it->country]++;
        }

        cout << "\n===== DATABASE STATISTICS =====\n";
        cout << "Total cities: " << cities.size() << endl;
        cout << "Total population: " << totalPop << endl;
        cout << "Average population: " << (totalPop / cities.size()) << endl;
        cout << "\nCities by country:\n";
        for (map<string, int>::iterator it = countryCount.begin(); it != countryCount.end(); ++it) {
            cout << "  " << it->first << ": " << it->second << " cities\n";
        }
    }

    // NEW FEATURE: Export to CSV
    bool exportToCSV(const string& filename) {
        ofstream file(filename.c_str());
        if (!file.is_open()) return false;

        file << "Name,X,Y,Population,Country\n";
        for (vector<City>::iterator it = cities.begin(); it != cities.end(); ++it) {
            file << it->name << "," << it->x << "," << it->y << ","
                 << it->population << "," << it->country << "\n";
        }
        file.close();
        return true;
    }

    // NEW FEATURE: Import from CSV
    bool importFromCSV(const string& filename) {
        ifstream file(filename.c_str());
        if (!file.is_open()) return false;

        string line;
        getline(file, line); // Skip header
        
        int imported = 0;
        while (getline(file, line)) {
            stringstream ss(line);
            string name, country, token;
            double x, y;
            int pop;

            getline(ss, name, ',');
            getline(ss, token, ','); x = atof(token.c_str());
            getline(ss, token, ','); y = atof(token.c_str());
            getline(ss, token, ','); pop = atoi(token.c_str());
            getline(ss, country, ',');

            if (insertCity(City(name, x, y, pop, country))) {
                imported++;
            }
        }
        file.close();
        cout << "Imported " << imported << " cities.\n";
        return true;
    }

    vector<City>& getAllCities() { return cities; }
};

class LinkedCityDB {
private:
    list<City> cities;

public:
    bool insertCity(const City& c) {
        for (list<City>::iterator it = cities.begin(); it != cities.end(); ++it) {
            if (it->name == c.name)
                return false;
        }
        cities.push_back(c);
        return true;
    }

    bool deleteByName(const string& name) {
        for (list<City>::iterator it = cities.begin(); it != cities.end(); ++it) {
            if (it->name == name) {
                cities.erase(it);
                return true;
            }
        }
        return false;
    }

    int deleteByCoordinates(double x, double y) {
        int count = 0;
        for (list<City>::iterator it = cities.begin(); it != cities.end();) {
            if (it->x == x && it->y == y) {
                it = cities.erase(it);
                count++;
            } else {
                ++it;
            }
        }
        return count;
    }

    City* searchByName(const string& name) {
        for (list<City>::iterator it = cities.begin(); it != cities.end(); ++it) {
            if (it->name == name)
                return &(*it);
        }
        return NULL;
    }

    vector<City> searchByCoordinates(double x, double y) {
        vector<City> result;
        for (list<City>::iterator it = cities.begin(); it != cities.end(); ++it) {
            if (it->x == x && it->y == y)
                result.push_back(*it);
        }
        return result;
    }

    vector<City> findCitiesInRadius(double centerX, double centerY, double radius) {
        vector<City> result;
        City center("center", centerX, centerY);
        for (list<City>::iterator it = cities.begin(); it != cities.end(); ++it) {
            if (it->distanceTo(center) <= radius) {
                result.push_back(*it);
            }
        }
        return result;
    }

    City* findNearestCity(double x, double y) {
        if (cities.empty()) return NULL;
        
        City point("point", x, y);
        City* nearest = &(*cities.begin());
        double minDist = nearest->distanceTo(point);

        for (list<City>::iterator it = cities.begin(); it != cities.end(); ++it) {
            double dist = it->distanceTo(point);
            if (dist < minDist) {
                minDist = dist;
                nearest = &(*it);
            }
        }
        return nearest;
    }
};

// NEW FEATURE: Performance comparison function
void runPerformanceTest(ArrayCityDB& arrayDB, LinkedCityDB& linkedDB, int numOperations) {
    cout << "\n===== PERFORMANCE TEST (" << numOperations << " operations) =====\n\n";
    
    vector<long long> arrayTimes, linkedTimes;
    
    // Test insertions
    for (int i = 0; i < numOperations; i++) {
        City c("testcity" + to_string(i), i * 1.5, i * 2.3, 1000 + i, "TestCountry");
        
        auto start = high_resolution_clock::now();
        arrayDB.insertCity(c);
        auto end = high_resolution_clock::now();
        arrayTimes.push_back(duration_cast<nanoseconds>(end - start).count());
        
        start = high_resolution_clock::now();
        linkedDB.insertCity(c);
        end = high_resolution_clock::now();
        linkedTimes.push_back(duration_cast<nanoseconds>(end - start).count());
    }
    
    long long arrayTotal = 0, linkedTotal = 0;
    for (size_t i = 0; i < arrayTimes.size(); i++) {
        arrayTotal += arrayTimes[i];
        linkedTotal += linkedTimes[i];
    }
    
    cout << "Average insertion time:\n";
    cout << "  Array: " << (arrayTotal / numOperations) << " ns\n";
    cout << "  Linked: " << (linkedTotal / numOperations) << " ns\n";
    
    if (arrayTotal < linkedTotal) {
        cout << "  Winner: Array is " << fixed << setprecision(2)
             << ((double)linkedTotal / arrayTotal) << "x faster\n";
    } else {
        cout << "  Winner: Linked is " << fixed << setprecision(2)
             << ((double)arrayTotal / linkedTotal) << "x faster\n";
    }
}

int main() {
    ArrayCityDB arrayDB;
    LinkedCityDB linkedDB;

    int choice;
    string name, country, filename;
    double x, y, radius;
    int population;

    cout << "===== ENHANCED CITY DATABASE SYSTEM =====\n";
    cout << "Featuring: Radius Search, Nearest City, Statistics, CSV Import/Export, and More!\n";

    do {
        cout << "\n===== MAIN MENU =====\n";
        cout << "1.  Insert City\n";
        cout << "2.  Delete City by Name\n";
        cout << "3.  Delete City by Coordinates\n";
        cout << "4.  Search City by Name\n";
        cout << "5.  Search City by Coordinates\n";
        cout << "6.  Find Cities within Radius (NEW!)\n";
        cout << "7.  Find Nearest City (NEW!)\n";
        cout << "8.  Display Top Cities by Population (NEW!)\n";
        cout << "9.  Display Database Statistics (NEW!)\n";
        cout << "10. Export to CSV (NEW!)\n";
        cout << "11. Import from CSV (NEW!)\n";
        cout << "12. Run Performance Test (NEW!)\n";
        cout << "0.  Exit\n";
        cout << "\nEnter choice: ";
        cin >> choice;
        cout << endl;

        if (choice == 1) {
            cout << "City name: ";
            cin >> name;
            cout << "X coordinate: ";
            cin >> x;
            cout << "Y coordinate: ";
            cin >> y;
            cout << "Population: ";
            cin >> population;
            cout << "Country: ";
            cin >> country;
            cout << endl;

            City c(name, x, y, population, country);

            high_resolution_clock::time_point start = high_resolution_clock::now();
            bool a = arrayDB.insertCity(c);
            high_resolution_clock::time_point end = high_resolution_clock::now();
            cout << "[Array] Insert time: "
                 << duration_cast<microseconds>(end - start).count() << " us\n";

            start = high_resolution_clock::now();
            bool l = linkedDB.insertCity(c);
            end = high_resolution_clock::now();
            cout << "[Linked] Insert time: "
                 << duration_cast<microseconds>(end - start).count() << " us\n\n";

            if (a) cout << "City inserted successfully!\n";
            else cout << "City already exists.\n";
        }

        else if (choice == 2) {
            cout << "City name: ";
            cin >> name;
            name = toLower(name);
            cout << endl;

            high_resolution_clock::time_point start = high_resolution_clock::now();
            bool a = arrayDB.deleteByName(name);
            high_resolution_clock::time_point end = high_resolution_clock::now();
            cout << "[Array] Delete time: "
                 << duration_cast<microseconds>(end - start).count() << " us\n";

            start = high_resolution_clock::now();
            bool l = linkedDB.deleteByName(name);
            end = high_resolution_clock::now();
            cout << "[Linked] Delete time: "
                 << duration_cast<microseconds>(end - start).count() << " us\n\n";

            if (a) cout << "City deleted successfully!\n";
            else cout << "City not found.\n";
        }

        else if (choice == 3) {
            cout << "X coordinate: ";
            cin >> x;
            cout << "Y coordinate: ";
            cin >> y;
            cout << endl;

            high_resolution_clock::time_point start = high_resolution_clock::now();
            int a = arrayDB.deleteByCoordinates(x, y);
            high_resolution_clock::time_point end = high_resolution_clock::now();
            cout << "[Array] Delete time: "
                 << duration_cast<microseconds>(end - start).count() << " us\n";

            start = high_resolution_clock::now();
            int l = linkedDB.deleteByCoordinates(x, y);
            end = high_resolution_clock::now();
            cout << "[Linked] Delete time: "
                 << duration_cast<microseconds>(end - start).count() << " us\n\n";

            cout << "Deleted " << a << " city(s).\n";
        }

        else if (choice == 4) {
            cout << "City name: ";
            cin >> name;
            name = toLower(name);
            cout << endl;

            high_resolution_clock::time_point start = high_resolution_clock::now();
            City* a = arrayDB.searchByName(name);
            high_resolution_clock::time_point end = high_resolution_clock::now();
            cout << "[Array] Search time: "
                 << duration_cast<microseconds>(end - start).count() << " us\n";

            start = high_resolution_clock::now();
            City* l = linkedDB.searchByName(name);
            end = high_resolution_clock::now();
            cout << "[Linked] Search time: "
                 << duration_cast<microseconds>(end - start).count() << " us\n\n";

            if (a != NULL) a->display();
            else cout << "City not found.\n";
        }

        else if (choice == 5) {
            cout << "X coordinate: ";
            cin >> x;
            cout << "Y coordinate: ";
            cin >> y;
            cout << endl;

            high_resolution_clock::time_point start = high_resolution_clock::now();
            vector<City> a = arrayDB.searchByCoordinates(x, y);
            high_resolution_clock::time_point end = high_resolution_clock::now();
            cout << "[Array] Search time: "
                 << duration_cast<microseconds>(end - start).count() << " us\n";

            start = high_resolution_clock::now();
            vector<City> l = linkedDB.searchByCoordinates(x, y);
            end = high_resolution_clock::now();
            cout << "[Linked] Search time: "
                 << duration_cast<microseconds>(end - start).count() << " us\n\n";

            if (a.empty())
                cout << "No cities found.\n";
            else {
                cout << "Found " << a.size() << " city(s):\n";
                for (size_t i = 0; i < a.size(); i++) {
                    a[i].display();
                }
            }
        }

        else if (choice == 6) {
            cout << "Center X coordinate: ";
            cin >> x;
            cout << "Center Y coordinate: ";
            cin >> y;
            cout << "Search radius: ";
            cin >> radius;
            cout << endl;

            high_resolution_clock::time_point start = high_resolution_clock::now();
            vector<City> a = arrayDB.findCitiesInRadius(x, y, radius);
            high_resolution_clock::time_point end = high_resolution_clock::now();
            cout << "[Array] Search time: "
                 << duration_cast<microseconds>(end - start).count() << " us\n";

            start = high_resolution_clock::now();
            vector<City> l = linkedDB.findCitiesInRadius(x, y, radius);
            end = high_resolution_clock::now();
            cout << "[Linked] Search time: "
                 << duration_cast<microseconds>(end - start).count() << " us\n\n";

            if (a.empty())
                cout << "No cities found within radius.\n";
            else {
                cout << "Found " << a.size() << " city(s) within radius " << radius << ":\n";
                for (size_t i = 0; i < a.size(); i++) {
                    City center("", x, y);
                    cout << "  Distance: " << fixed << setprecision(2)
                         << a[i].distanceTo(center) << " - ";
                    a[i].display();
                }
            }
        }

        else if (choice == 7) {
            cout << "X coordinate: ";
            cin >> x;
            cout << "Y coordinate: ";
            cin >> y;
            cout << endl;

            high_resolution_clock::time_point start = high_resolution_clock::now();
            City* a = arrayDB.findNearestCity(x, y);
            high_resolution_clock::time_point end = high_resolution_clock::now();
            cout << "[Array] Search time: "
                 << duration_cast<microseconds>(end - start).count() << " us\n\n";

            if (a != NULL) {
                City point("", x, y);
                cout << "Nearest city (distance: " << fixed << setprecision(2)
                     << a->distanceTo(point) << "):\n";
                a->display();
            } else {
                cout << "No cities in database.\n";
            }
        }

        else if (choice == 8) {
            int topN;
            cout << "How many top cities to display? ";
            cin >> topN;
            cout << endl;

            vector<City> sorted = arrayDB.getCitiesByPopulation();
            cout << "Top " << min(topN, (int)sorted.size()) << " cities by population:\n";
            for (int i = 0; i < min(topN, (int)sorted.size()); i++) {
                cout << (i + 1) << ". ";
                sorted[i].display();
            }
        }

        else if (choice == 9) {
            arrayDB.displayStatistics();
        }

        else if (choice == 10) {
            cout << "Enter filename (e.g., cities.csv): ";
            cin >> filename;
            if (arrayDB.exportToCSV(filename)) {
                cout << "Database exported successfully to " << filename << endl;
            } else {
                cout << "Export failed.\n";
            }
        }

        else if (choice == 11) {
            cout << "Enter filename (e.g., cities.csv): ";
            cin >> filename;
            if (!arrayDB.importFromCSV(filename)) {
                cout << "Import failed. File not found or invalid format.\n";
            }
        }

        else if (choice == 12) {
            int numOps;
            cout << "Number of operations to test: ";
            cin >> numOps;
            runPerformanceTest(arrayDB, linkedDB, numOps);
        }

    } while (choice != 0);

    cout << "\nThank you for using the Enhanced City Database System!\n";
    return 0;
}
