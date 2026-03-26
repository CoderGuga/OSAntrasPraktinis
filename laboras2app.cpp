#include <iostream>
#include <chrono>
#include <string>
#include <cmath>
#include <windows.h> // For LoadLibrary, GetProcAddress, FreeLibrary

typedef void (*StartTimerFunc)();
typedef double (*GetElapsedTimeFunc)();
typedef void (*DestroyTimerFunc)();

typedef void (*OpenControlPanelComponentFunc)(const std::string&);
typedef void (*CreateFolderStructureFunc)();
typedef void (*DeleteFolderStructureFunc)();
typedef void (*CalculateTschirnhausenCubicFunc)(double, double, double, int);
typedef void (*MergeAndSortDataFunc)(int);

void waitForUserInput(const std::string& message, bool manualMode) {
    if (manualMode) {
        std::cout << message << " Press Enter to continue...";
        std::cin.ignore();
    }
}

int main() {
    // Ask the user for the mode
    bool manualMode = false;
    std::cout << "Choose mode: 1 for manual input to continue, 2 for automatic: ";
    int modeChoice;
    std::cin >> modeChoice;
    std::cin.ignore(); // Clear the newline character
    manualMode = (modeChoice == 1);

    // Load the DLL
    HMODULE hDll = LoadLibrary(L"laboras2.dll");
    if (!hDll) {
        std::cerr << "Failed to load DLL!" << std::endl;
        return 1;
    }

    StartTimerFunc _StartTimer = (StartTimerFunc)GetProcAddress(hDll, "StartTimer");
    GetElapsedTimeFunc _GetElapsedTime = (GetElapsedTimeFunc)GetProcAddress(hDll, "GetElapsedTime");
    DestroyTimerFunc _DestroyTimer = (DestroyTimerFunc)GetProcAddress(hDll, "DestroyTimer");
    OpenControlPanelComponentFunc _OpenControlPanelComponent = (OpenControlPanelComponentFunc)GetProcAddress(hDll, "OpenControlPanelComponent");
    CreateFolderStructureFunc _CreateFolderStructure = (CreateFolderStructureFunc)GetProcAddress(hDll, "CreateFolderStructure");
    DeleteFolderStructureFunc _DeleteFolderStructure = (DeleteFolderStructureFunc)GetProcAddress(hDll, "DeleteFolderStructure");
    CalculateTschirnhausenCubicFunc _CalculateTschirnhausenCubic = (CalculateTschirnhausenCubicFunc)GetProcAddress(hDll, "CalculateTschirnhausenCubic");
    MergeAndSortDataFunc _MergeAndSortData = (MergeAndSortDataFunc)GetProcAddress(hDll, "MergeAndSortData");

    if (!_StartTimer || !_GetElapsedTime || !_DestroyTimer || !_CreateFolderStructure || !_DeleteFolderStructure || !_CalculateTschirnhausenCubic || !_MergeAndSortData || !_OpenControlPanelComponent) {
        std::cerr << "Failed to get function addresses!" << std::endl;
        FreeLibrary(hDll);
        return 1;
    }

    waitForUserInput("Starting the timer.", manualMode);
    _StartTimer();

    // Student ID (replace with your actual ID)
    long long studentID = 1234567890123; // Example ID

    // Calculate the range and step size
    double x0 = -(studentID % 19);
    double xn = studentID % 25;
    double deltaX = static_cast<double>(studentID) / 1000000000000.0;

    waitForUserInput("Creating the folder structure.", manualMode);
    _CreateFolderStructure();

    // Calculate [X, Y] pairs for F = -2, -1, 0, 1, 2
    for (int F = -2; F <= 2; ++F) {
        waitForUserInput("Calculating Tschirnhausen cubic for F = " + std::to_string(F) + ".", manualMode);
        _CalculateTschirnhausenCubic(x0, xn, deltaX, F);
    }

    for (int F = -2; F <= 2; ++F) {
        waitForUserInput("Merging and sorting data for F = " + std::to_string(F) + ".", manualMode);
        std::string outputFileName = "MergedData_F" + std::to_string(F) + ".txt";
        _MergeAndSortData(F);
    }

    waitForUserInput("Deleting the folder structure.", manualMode);
    _DeleteFolderStructure();

    waitForUserInput("Getting elapsed time.", manualMode);
    double elapsedTime = _GetElapsedTime();
    _DestroyTimer();
    std::cout << "Total execution time: " << elapsedTime << " seconds" << std::endl;

    waitForUserInput("Opening a Control Panel component.", manualMode);
    std::string component;
    std::cout << "Enter the Control Panel component to open (e.g., Display, Security, Power, Storage, Update): ";
    std::getline(std::cin, component);
    _OpenControlPanelComponent(component);

    waitForUserInput("Job done.", manualMode);

    FreeLibrary(hDll);

    return 0;
}