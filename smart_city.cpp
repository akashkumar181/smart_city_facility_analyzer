#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <algorithm>
#include <limits>
#include <sstream>
#include <iomanip>

using namespace std;

class Facility {
public:
    string name;
    string type;
    double rating;
    double latitude;
    double longitude;

    Facility() : rating(0), latitude(0), longitude(0) {}
    Facility(string n, string t, double r, double lat, double lon) 
        : name(n), type(t), rating(r), latitude(lat), longitude(lon) {}
};

class SmartCity {
private:
    vector<Facility> facilities;
    const string filename = "facilities.txt";
    const char DELIM = '|';

    string toLower(string str) {
        transform(str.begin(), str.end(), str.begin(), ::tolower);
        return str;
    }

    // Calculates real-world distance in Kilometers
    double calculateDistanceKm(double lat1, double lon1, double lat2, double lon2) {
        double dx = lat1 - lat2;
        double dy = lon1 - lon2;
        // 1 degree is roughly 111.32 km
        return sqrt(dx * dx + dy * dy) * 111.32; 
    }

    // Helper to format distance into km or m
    string formatDistance(double distKm) {
        stringstream ss;
        if (distKm < 1.0) {
            // Convert to meters if less than 1km
            ss << fixed << setprecision(0) << (distKm * 1000) << " m";
        } else {
            // Keep as kilometers
            ss << fixed << setprecision(2) << distKm << " km";
        }
        return ss.str();
    }

    void clearBuffer() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

public:
    SmartCity() { loadFromFile(); }

    void addFacility() {
        string name, type;
        double rating, lat, lon;
        clearBuffer();
        cout << "\nEnter Facility Name: "; getline(cin, name);
        cout << "Enter Facility Type (school/college/hospital): "; getline(cin, type);
        
        while (true) {
            cout << "Enter Rating (0.0 - 5.0): ";
            if (cin >> rating && rating >= 0 && rating <= 5) break;
            cout << "Invalid input. "; cin.clear(); clearBuffer();
        }
        cout << "Enter Latitude: "; cin >> lat;
        cout << "Enter Longitude: "; cin >> lon;

        facilities.push_back(Facility(name, type, rating, lat, lon));
        saveToFile();
        cout << "\n✅ Facility Added Successfully!\n";
    }

    void findBestFacility() {
        if (facilities.empty()) {
            cout << "\n⚠ No Facilities Available.\n";
            return;
        }

        string searchType;
        double uLat, uLon;
        clearBuffer();
        cout << "\nSearch Type (e.g., college): "; getline(cin, searchType);
        searchType = toLower(searchType);
        cout << "Your Latitude: "; cin >> uLat;
        cout << "Your Longitude: "; cin >> uLon;

        Facility* best = nullptr;
        double highestScore = -1.0;

        for (auto &f : facilities) {
            if (toLower(f.type) == searchType) {
                double distKm = calculateDistanceKm(uLat, uLon, f.latitude, f.longitude);
                
                // YOUR LOGIC: Prioritize proximity so 4.5/12km beats 4.6/15km
                // Using distance squared creates a strong preference for closer locations
                double score = f.rating / pow(distKm + 1.0, 2);

                if (score > highestScore) {
                    highestScore = score;
                    best = &f;
                }
            }
        }

        if (best) {
            double d = calculateDistanceKm(uLat, uLon, best->latitude, best->longitude);
            cout << "\n🏆 BEST MATCH FOUND (Smart Selection)";
            cout << "\nName     : " << best->name;
            cout << "\nRating   : " << fixed << setprecision(1) << best->rating << "/5.0";
            cout << "\nDistance : " << formatDistance(d) << endl;
        } else {
            cout << "\n❌ No matches found for that type.\n";
        }
    }

    void displayAll() {
        if (facilities.empty()) { cout << "\n⚠ List is empty.\n"; return; }
        cout << "\n" << left << setw(20) << "NAME" << setw(15) << "TYPE" << setw(10) << "RATING" << "LOCATION" << endl;
        cout << string(60, '-') << endl;
        for (const auto &f : facilities) {
            cout << left << setw(20) << f.name << setw(15) << f.type << setw(10) << f.rating 
                 << "(" << f.latitude << ", " << f.longitude << ")" << endl;
        }
    }

    void deleteByName() {
        string name; clearBuffer();
        cout << "\nName to Delete: "; getline(cin, name);
        string sn = toLower(name);
        auto oldSize = facilities.size();
        facilities.erase(remove_if(facilities.begin(), facilities.end(),
            [&](Facility &f) { return toLower(f.name) == sn; }), facilities.end());
        
        if(facilities.size() < oldSize) {
            saveToFile();
            cout << "\n✅ Deleted successfully.\n";
        } else {
            cout << "\n❌ Facility not found.\n";
        }
    }

    void saveToFile() {
        ofstream file(filename);
        for (const auto &f : facilities)
            file << f.name << DELIM << f.type << DELIM << f.rating << DELIM << f.latitude << DELIM << f.longitude << "\n";
    }

    void loadFromFile() {
        facilities.clear();
        ifstream file(filename);
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string n, t, r_s, la_s, lo_s;
            try {
                if (getline(ss, n, DELIM) && getline(ss, t, DELIM) && 
                    getline(ss, r_s, DELIM) && getline(ss, la_s, DELIM) && getline(ss, lo_s, DELIM)) {
                    facilities.emplace_back(n, t, stod(r_s), stod(la_s), stod(lo_s));
                }
            } catch (...) { continue; }
        }
    }
};

int main() {
    SmartCity system;
    int choice;
    while (true) {
        cout << "\n--- SMART CITY SYSTEM ---\n1. Add | 2. Display | 3. Find Best | 4. Delete | 5. Exit\nChoice: ";
        if (!(cin >> choice)) { cin.clear(); cin.ignore(1000, '\n'); continue; }
        if (choice == 1) system.addFacility();
        else if (choice == 2) system.displayAll();
        else if (choice == 3) system.findBestFacility();
        else if (choice == 4) system.deleteByName();
        else if (choice == 5) break;
    }
    return 0;
}