#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>   // optional
using namespace std;

// Initialize Database
void initializeDatabase() {
    ifstream file("cp project data.csv");
    if (!file) {  // if file does not exist
        ofstream newFile("cp project data.csv");
        newFile << "Sr. No.,Student Name,Contact No.,City,Semester\n";  // CSV headers
        newFile.close();
        cout << "CSV file created with headers.\n";
    } else {
        cout << "CSV file already exists.\n";
    }
}

// Check Unique ID (Sr. No.)
bool isUnique(int id) {
    ifstream file("cp project data.csv");
    string line;
    getline(file, line); // skip headers
    while (getline(file, line)) {
        stringstream ss(line);
        string s_no;
        getline(ss, s_no, ',');

        // Convert Sr. No. to int without stoi for Dev C++ compatibility
        stringstream convert(s_no);
        int number;
        convert >> number;

        if (number == id) return false; // duplicate
    }
    return true;
}

// Append New Record
void appendRecord(int id, string name, long long contact, string city, string semester) {
    if (isUnique(id)) {
        ofstream file("cp project data.csv", ios::app);
        file << id << "," << name << "," << contact << "," << city << "," << semester << "\n";
        file.close();
        cout << "Record added: " << id << "\n";
    } else {
        cout << "Duplicate ID. Record not added.\n";
    }
}

// Search by ID (Line-by-Line Output)
void searchByID(int id) {
    ifstream file("cp project data.csv");
    string line;
    getline(file, line); // skip headers
    bool found = false;
    while (getline(file, line)) {
        stringstream ss(line);
        string s_no, name, contact, city, semester;

        getline(ss, s_no, ',');
        getline(ss, name, ',');
        getline(ss, contact, ',');
        getline(ss, city, ',');
        getline(ss, semester, ',');

        stringstream convert(s_no);
        int number;
        convert >> number;

        if (number == id) {
            cout << "Sr. No.: " << s_no << "\n";
            cout << "Name: " << name << "\n";
            cout << "Contact No.: " << contact << "\n";
            cout << "City: " << city << "\n";
            cout << "Semester: " << semester << "\n";
            cout << "-------------------------\n";
            found = true;
            break;
        }
    }
    if (!found) cout << "ID not found.\n";
}

// Update Record by ID
void updateRecord(int id, string newData) {
    ifstream file("cp project data.csv");
    ofstream temp("temp.csv");
    string line;

    getline(file, line); // headers
    temp << line << "\n";

    while (getline(file, line)) {
        stringstream ss(line);
        string s_no;
        getline(ss, s_no, ',');

        stringstream convert(s_no);
        int number;
        convert >> number;

        if (number == id) {
            temp << newData << "\n"; // replace line
        } else {
            temp << line << "\n";
        }
    }

    file.close();
    temp.close();

    remove("cp project data.csv");
    rename("temp.csv", "cp project data.csv");

    cout << "Record updated for ID: " << id << "\n";
}

// Main Program
int main() {
    initializeDatabase();

    while (true) {
        cout << "\n1. Search Record\n2. Update Record\n3. Add Record\n4. Exit\nChoose option: ";
        int choice;
        cin >> choice;

        if (choice == 1) {
            int id;
            cout << "Enter Sr. No.: ";
            cin >> id;
            searchByID(id);
        } else if (choice == 2) {
            int id;
            string newData;
            cout << "Enter Sr. No. to Update: ";
            cin >> id;
            cin.ignore();
            cout << "Enter new data (Sr. No.,Student Name,Contact No.,City,Semester): ";
            getline(cin, newData);
            updateRecord(id, newData);
        } else if (choice == 3) {
            int id;
            string name, city, semester;
            long long contact;
            cout << "Enter Sr. No.: "; cin >> id;
            cin.ignore();
            cout << "Enter Student Name: "; getline(cin, name);
            cout << "Enter Contact No.: "; cin >> contact; cin.ignore();
            cout << "Enter City: "; getline(cin, city);
            cout << "Enter Semester: "; getline(cin, semester);
            appendRecord(id, name, contact, city, semester);
        } else if (choice == 4) {
            cout << "Exiting...\n";
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
