#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>


#include "utilities.h"

double add(double a, double b){
    return a + b;
}

void savePrologue(std::string* inputFileName, std::string* outputFileName, std::string* pattern)
{
    std::ifstream inputFile  ( *inputFileName);
    std::ofstream outputFile (*outputFileName);
    std::string line;
    bool patternFound = false;

    if(!inputFile.is_open())
    {
        std::cerr<<"Error: Unable to open input file."<<std::endl;
        return;
    }

    if(!outputFile.is_open())
    {
        std::cerr<<"Error: Unable to open output file."<<std::endl;
        return;
    }

    while(std::getline(inputFile, line))
    {
        outputFile<<line<<'\n';

        if(line.find(*pattern) == 0)
        {
            patternFound = true;
            break;
        }
    }

    inputFile.close();
    outputFile.close();

}

void extractFromMeshToEnd(const std::string* inputFileName, std::string* outputFileName, int targetLayer) {
    std::ifstream inputFile(*inputFileName);
    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open file " << inputFileName << std::endl;
        return;
    }

    std::ofstream outputFile(*outputFileName);
    if (!outputFile.is_open()) {
        std::cerr << "Error: Could not create file " << outputFileName << std::endl;
        inputFile.close();
        return;
    }

    std::string line;
    std::vector<std::string> buffer; // Buffer to hold lines after the last `;MESH` line
    std::string lastMeshLine;
    std::string targetLayerLine = ";LAYER:" + std::to_string(targetLayer);
    bool foundLayer = false;
    bool copyLines = false;

    while (std::getline(inputFile, line)) {
        // Track the last ";MESH" line
        if (line.rfind(";MESH", 0) == 0) 
        {
            // Line starts with ";MESH"
            lastMeshLine = line;
            buffer.clear(); // Clear the buffer since this is a new `;MESH` line
        }

        // Add lines to the buffer after the last `;MESH` line
        if (!lastMeshLine.empty()) 
        {
            buffer.push_back(line);
        }

        // Check for the target layer
        if (line == targetLayerLine) 
        {
            foundLayer = true;
            break;
        }
    }

    // Write the buffered lines (from the last `;MESH` to the target `;LAYER:` line) to the output file
    if (foundLayer && !lastMeshLine.empty()) {
        for (const auto& bufferedLine : buffer) 
        {
            outputFile << bufferedLine << "\n";
        }

        // Copy the rest of the file starting from the target layer
        while (std::getline(inputFile, line)) 
        {
            outputFile << line << "\n";
        }

        std::cout << "Prologue has been written to " << *outputFileName << "." << std::endl;
    } else {
        std::cerr << "Error: Layer " << targetLayer << " not found, or no `;MESH` line exists before it." << std::endl;
    }

    inputFile.close();
    outputFile.close();
}

void appendFiles(std::string* epilogueFile, std::string* prologueFile, std::string* combinedFile) 
{
    std::ifstream inputFile1(*epilogueFile); // File with the epilogue
    if (!inputFile1.is_open()) 
    {
        std::cerr << "Error: Could not open file " << epilogueFile << std::endl;
        return;
    }

    std::ifstream inputFile2(*prologueFile); // File with the prologue
    if (!inputFile2.is_open()) 
    {
        std::cerr << "Error: Could not open file " << prologueFile << std::endl;
        inputFile1.close();
        return;
    }

    std::ofstream outputFile(*combinedFile); // Output file
    if (!outputFile.is_open()) 
    {
        std::cerr << "Error: Could not create file " << combinedFile << std::endl;
        inputFile1.close();
        inputFile2.close();
        return;
    }

    // Copy contents of the epilogue file into the output file
    std::string line;
    while (std::getline(inputFile1, line)) 
    {
        outputFile << line << "\n";
    }

    // Copy contents of the prologue file into the output file
    while (std::getline(inputFile2, line)) 
    {
        outputFile << line << "\n";
    }

    std::cout << "Files have been successfully combined into " << *combinedFile << "." << std::endl;

    inputFile1.close();
    inputFile2.close();
    outputFile.close();
}

void updateZValues(std::string* inputFile, std::string* outputFile) 
{
    std::ifstream inFile ( *inputFile);  // Open input file
    std::ofstream outFile(*outputFile); // Open output file

    if (!inFile) 
    {
        std::cerr << "Error opening input file!" << std::endl;
        return;
    }

    if(!outFile) 
    {
        std::cerr << "Error opening output file!" << std::endl;
        return;
    }

    std::string line;
    double zValue;  // Starting Z value
    std::cout<<"Enter starting Z value: ";
    std::cin>>zValue;

    double zIncrementValue;
    std::cout<<"Enter Z increment value: ";
    std::cin>>zIncrementValue;

    while (std::getline(inFile, line)) {
        // Search for 'Z' in the line
        size_t pos = line.find('Z');
        
        while (pos != std::string::npos) {
            // Extract the substring after 'Z'
            std::string afterZ = line.substr(pos + 1);
            
            // Check if the next character is a number (valid Z value)
            std::istringstream iss(afterZ);
            double tempZ;
            if (iss >> tempZ) {
                // If a valid Z value is found, update it
                std::string newZValue = "Z" + std::to_string(zValue);
                line.replace(pos, afterZ.find_first_of(' '), newZValue);  // Replace Z value in the line
                zValue += zIncrementValue;  // Increment Z value by 0.4
                break;  // Only replace the first Z value found
            }
            pos = line.find('Z', pos + 1);  // Look for the next 'Z' if exists
        }

        // Write the modified line to the output file
        outFile << line << std::endl;
    }

    inFile.close();  // Close input file
    outFile.close();  // Close output file
}