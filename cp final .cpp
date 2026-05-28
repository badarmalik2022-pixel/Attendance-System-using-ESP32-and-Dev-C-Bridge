#include <windows.h>
#include <iostream>
using namespace std;

int main() {
    HANDLE hSerial = CreateFile("\\\\.\\COM5", GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hSerial == INVALID_HANDLE_VALUE) {
        cerr << "Error opening serial port COM5!" << endl;
        return 1;
    }

    // Serial configuration
    DCB dcb = {0};
    dcb.DCBlength = sizeof(dcb);
    GetCommState(hSerial, &dcb);
    dcb.BaudRate = CBR_115200;
    dcb.ByteSize = 8;
    dcb.StopBits = ONESTOPBIT;
    dcb.Parity = NOPARITY;
    SetCommState(hSerial, &dcb);

    cout << "Bridge ready. Enter student ID (1-10) to request from ESP32:" << endl;

    while (true) {
        int id;
        cout << "Enter ID (0 to exit): ";
        cin >> id;
        if (id == 0) break;

        // Send ID to ESP32
        string idStr = to_string(id) + "\n"; // add newline for ESP32 parseInt
        DWORD bytesWritten;
        WriteFile(hSerial, idStr.c_str(), idStr.length(), &bytesWritten, NULL);

        // Wait for ESP32 response
        char buffer[512] = {0};
        DWORD bytesRead = 0;

        Sleep(100); // small delay for ESP32 to process

        if (ReadFile(hSerial, buffer, sizeof(buffer)-1, &bytesRead, NULL) && bytesRead > 0) {
            buffer[bytesRead] = '\0';
            cout << buffer;
        } else {
            cout << "No response received from ESP32." << endl;
        }

        cout << "------------------------" << endl;
    }

    CloseHandle(hSerial);
    cout << "Bridge closed." << endl;
    return 0;
}
