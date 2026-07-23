// This is a little console you can compile all it does is allow you to talk to the rylr 998, just enter the COM port, and then you can send commands like AT
/*
  AT+ADDRESS?
  AT+NETWORKID?
  AT+BAND?
  AT+PARAMETER?
*/
// https://reyax.com/upload/products_download/download_file/LoRa_AT_Command_RYLR998_RYLR498_EN.pdf

#include <windows.h>
#include <iostream>
#include <string>
#include <vector>

std::vector<std::string> findPorts() {
    std::vector<std::string> ports;

    for (int i = 1; i <= 50; i++) {
        std::string port = "COM" + std::to_string(i);

        HANDLE h = CreateFileA(
            ("\\\\.\\" + port).c_str(),
            0,
            0,
            nullptr,
            OPEN_EXISTING,
            0,
            nullptr
        );

        if (h != INVALID_HANDLE_VALUE) {
            ports.push_back(port);
            CloseHandle(h);
        }
    }

    return ports;
}

int main() {
    auto ports = findPorts();

    if (ports.empty()) {
        std::cout << "No COM ports found.\n";
        return 0;
    }

    std::cout << "COM ports found:\n";

    for (int i = 0; i < ports.size(); i++) {
        std::cout << i + 1 << ": " << ports[i] << "\n";
    }

    int choice;
    std::cout << "\nPick a port: ";
    std::cin >> choice;
    std::cin.ignore();

    if (choice < 1 || choice > ports.size()) {
        std::cout << "Invalid choice.\n";
        return 0;
    }

    std::string port = ports[choice - 1];

    HANDLE serial = CreateFileA(
        ("\\\\.\\" + port).c_str(),
        GENERIC_READ | GENERIC_WRITE,
        0,
        nullptr,
        OPEN_EXISTING,
        0,
        nullptr
    );

    if (serial == INVALID_HANDLE_VALUE) {
        std::cout << "Couldn't open " << port << "\n";
        return 0;
    }

    DCB settings = {};
    settings.DCBlength = sizeof(settings);

    GetCommState(serial, &settings);

    settings.BaudRate = CBR_115200;
    settings.ByteSize = 8;
    settings.Parity = NOPARITY;
    settings.StopBits = ONESTOPBIT;

    SetCommState(serial, &settings);

    std::cout << "\nConnected to " << port << "\n";
    std::cout << "Type exit to quit.\n\n";

    while (true) {
        std::string message;

        std::cout << "> ";
        getline(std::cin, message);

        if (message == "exit")
            break;

        message += "\r\n";

        DWORD sent;
        WriteFile(serial, message.c_str(), message.size(), &sent, nullptr);

        Sleep(100);

        char buffer[256];
        DWORD received;

        if (ReadFile(serial, buffer, sizeof(buffer) - 1, &received, nullptr)) {
            buffer[received] = 0;
            std::cout << buffer;
        }

        std::cout << "\n";
    }

    CloseHandle(serial);
}
