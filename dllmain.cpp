// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"
#include <chrono>
#include <string>
#include <filesystem>
#include <fstream>
#include <cmath>
#include <vector>
#include <algorithm>

// Define this to export functions from this DLL
#define EXPORTING_DLL

#ifdef EXPORTING_DLL
#define DLL_API __declspec(dllexport)
#else
#define DLL_API __declspec(dllimport)
#endif

// Timer implementation with a static instance
static std::chrono::time_point<std::chrono::high_resolution_clock>* timerStart = nullptr;

// Function to start the timer
extern "C" DLL_API void StartTimer() {
    if (timerStart == nullptr) {
        timerStart = new std::chrono::time_point<std::chrono::high_resolution_clock>();
    }
    *timerStart = std::chrono::high_resolution_clock::now();
}

// Function to get the elapsed time in milliseconds
extern "C" DLL_API double GetElapsedTime() {
    if (timerStart == nullptr) {
        return -1.0; // Timer not started
    }
    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed = end_time - *timerStart;
    return elapsed.count();
}

// Function to destroy the timer
extern "C" DLL_API void DestroyTimer() {
    if (timerStart != nullptr) {
        delete timerStart;
        timerStart = nullptr;
    }
}

// Function to open Control Panel components
extern "C" DLL_API void OpenControlPanelComponent(const std::string& component) {
    std::string command;

    if (component == "Display") {
        command = "control /name Microsoft.Display";
    } else if (component == "Security") {
        command = "control /name Microsoft.SecurityCenter";
    } else if (component == "Power") {
        command = "control /name Microsoft.PowerOptions";
    } else if (component == "Storage") {
        command = "control /name Microsoft.StorageSpaces";
    } else if (component == "Update") {
        command = "control /name Microsoft.WindowsUpdate";
    } else {
        return; // Invalid component
    }

    // Execute the command
    system(command.c_str());
}

// Function to create the folder structure
extern "C" DLL_API void CreateFolderStructure() {
    namespace fs = std::filesystem;

    // Create the root folder "Rutkauskas"
    fs::path rootFolder = "Rutkauskas";
    if (!fs::exists(rootFolder)) {
        fs::create_directory(rootFolder);
    }

    // Create three subfolders "Gabrielius1", "Gabrielius2", "Gabrielius3"
    for (int i = 1; i <= 3; ++i) {
        fs::path subFolder = rootFolder / ("Gabrielius" + std::to_string(i));
        if (!fs::exists(subFolder)) {
            fs::create_directory(subFolder);
        }

        // Create three subfolders inside each "Gabrielius{n}" folder
        for (int j = 1; j <= 3; ++j) {
            fs::path nestedFolder = subFolder / (subFolder.filename().string() + "Gabrielius" + std::to_string(j));
            if (!fs::exists(nestedFolder)) {
                fs::create_directory(nestedFolder);
            }
        }
    }
}

// Function to delete the folder structure created by CreateFolderStructure
extern "C" DLL_API void DeleteFolderStructure() {
    namespace fs = std::filesystem;

    // Define the root folder "Rutkauskas"
    fs::path rootFolder = "Rutkauskas";

    // Check if the root folder exists
    if (fs::exists(rootFolder) && fs::is_directory(rootFolder)) {
        // Remove all contents of the root folder recursively
        fs::remove_all(rootFolder);
    }
}

// Function to calculate the Tschirnhausen cubic and write results cyclically into files for a given F value
extern "C" DLL_API void CalculateTschirnhausenCubic(double x0, double xn, double deltaX, int F) {
    namespace fs = std::filesystem;

    // Define the root folder and subfolder structure
    fs::path rootFolder = "Rutkauskas";
    if (!fs::exists(rootFolder)) {
        CreateFolderStructure();
    }

    // Collect all subfolders to write files cyclically
    std::vector<fs::path> subfolders;
    for (int i = 1; i <= 3; ++i) {
        fs::path subFolder = rootFolder / ("Gabrielius" + std::to_string(i));
        for (int j = 1; j <= 3; ++j) {
            fs::path nestedFolder = subFolder / (subFolder.filename().string() + "Gabrielius" + std::to_string(j));
            if (fs::exists(nestedFolder)) {
                subfolders.push_back(nestedFolder);
            }
        }
    }

    if (subfolders.empty()) {
        return; // No valid folders to write to
    }

    // Calculate the Tschirnhausen cubic and write results cyclically into files for the given F value
    size_t folderIndex = 0;
    for (double x = x0; x <= xn; x += deltaX) {
        double ySquared = x * x * x + 3 * x * x - F; // Rearrange F = x^3 + 3x^2 - y^2 to solve for y^2
        if (ySquared < 0) {
            continue; // Skip invalid points where y^2 < 0
        }

        double y = std::sqrt(ySquared);

        // Write the (X, Y) pair to the current folder's file for this F value
        fs::path filePath = subfolders[folderIndex] / ("data_F" + std::to_string(F) + ".txt");
        std::ofstream outFile(filePath, std::ios::app);
        if (outFile.is_open()) {
            outFile << x << ", " << y << "\n";
            outFile.close();
        }

        // Cycle to the next folder
        folderIndex = (folderIndex + 1) % subfolders.size();
    }
}

// Function to merge data points for a specific F, sort by X, and write to a single file in the root folder
extern "C" DLL_API void MergeAndSortData(int F) {
    namespace fs = std::filesystem;

    // Define the root folder and subfolder structure
    fs::path rootFolder = "Rutkauskas";
    if (!fs::exists(rootFolder)) {
        return; // Root folder does not exist
    }

    // Collect all data points for the specified F
    std::vector<std::pair<double, double>> dataPoints;
    for (const auto& dirEntry : fs::recursive_directory_iterator(rootFolder)) {
        if (dirEntry.is_regular_file() && dirEntry.path().filename() == ("data_F" + std::to_string(F) + ".txt")) {
            std::ifstream inFile(dirEntry.path());
            if (inFile.is_open()) {
                double x, y;
                char comma;
                while (inFile >> x >> comma >> y) {
                    dataPoints.emplace_back(x, y);
                }
                inFile.close();
            }

            // Delete the intermediate file
            fs::remove(dirEntry.path());
        }
    }

    // Sort the data points by X
    std::sort(dataPoints.begin(), dataPoints.end());

    // Write the merged and sorted data to a single file in the root folder
    fs::path outputFilePath = rootFolder.parent_path() / ("data_F" + std::to_string(F) + ".txt"); //this this htis
    std::ofstream outFile(outputFilePath);
    if (outFile.is_open()) {
        for (const auto& point : dataPoints) {
            outFile << point.first << ", " << point.second << "\n";
        }
        outFile.close();
    }
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

