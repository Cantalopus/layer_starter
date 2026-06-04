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

    if(!inputFile.is_open()){
        std::cerr<<"Error: Unable to open input file."<<std::endl;
        return;
    }

    if(!outputFile.is_open()){
        std::cerr<<"Error: Unable to open output file."<<std::endl;
        return;
    }

    while(std::getline(inputFile, line)){
        outputFile<<line<<'\n';
        if(line.find(*pattern) == 0){
            patternFound = true;
            break;
        }
    }

    inputFile.close();
    outputFile.close();

}

void extractFromMeshToEnd(const std::string* inputFileName, std::string* outputFileName, int targetLayer) {
    std::ifstream inputFile(*inputFileName);
    if (!inputFile.is_open()){
        std::cerr << "Error: Could not open file " << inputFileName << std::endl;
        return;
    }

    std::ofstream outputFile(*outputFileName);
    if (!outputFile.is_open()){
        std::cerr << "Error: Could not create file " << outputFileName << std::endl;
        inputFile.close();
        return;
    }

    std::string line;
    std::vector<std::string> buffer;
    std::string lastMeshLine;
    std::string targetLayerLine = ";LAYER:" + std::to_string(targetLayer);
    bool foundLayer = false;
    bool copyLines = false;

    while (std::getline(inputFile, line)){
        if (line.rfind(";MESH", 0) == 0){
            lastMeshLine = line;
            buffer.clear(); 
        }

        if (!lastMeshLine.empty()){
            buffer.push_back(line);
        }

        if (line == targetLayerLine){
            foundLayer = true;
            break;
        }
    }

    if (foundLayer && !lastMeshLine.empty()){
        for (const auto& bufferedLine : buffer){
            outputFile << bufferedLine << "\n";
        }

        while (std::getline(inputFile, line)){
            outputFile << line << "\n";
        }

        std::cout << "Prologue has been written to " << *outputFileName << "." << std::endl;
    }else{
        std::cerr << "Error: Layer " << targetLayer << " not found, or no `;MESH` line exists before it." << std::endl;
    }

    inputFile.close();
    outputFile.close();
}

void appendFiles(std::string* epilogueFile, std::string* prologueFile, std::string* combinedFile){
    std::ifstream inputFile1(*epilogueFile); 
    if (!inputFile1.is_open()){
        std::cerr << "Error: Could not open file " << epilogueFile << std::endl;
        return;
    }

    std::ifstream inputFile2(*prologueFile);
    if (!inputFile2.is_open()){
        std::cerr << "Error: Could not open file " << prologueFile << std::endl;
        inputFile1.close();
        return;
    }

    std::ofstream outputFile(*combinedFile);
    if (!outputFile.is_open()){
        std::cerr << "Error: Could not create file " << combinedFile << std::endl;
        inputFile1.close();
        inputFile2.close();
        return;
    }

    std::string line;
    while (std::getline(inputFile1, line)){
        outputFile << line << "\n";
    }

    while (std::getline(inputFile2, line)){
        outputFile << line << "\n";
    }

    std::cout << "Files have been successfully combined into " << *combinedFile << "." << std::endl;

    inputFile1.close();
    inputFile2.close();
    outputFile.close();
}

void updateZValues(std::string* inputFile, std::string* outputFile){
    std::ifstream inFile (*inputFile);  
    std::ofstream outFile(*outputFile);

    if (!inFile){
        std::cerr << "Error opening input file!" << std::endl;
        return;
    }

    if(!outFile){
        std::cerr << "Error opening output file!" << std::endl;
        return;
    }

    std::string line;
    double zValue; 
    std::cout<<"Enter starting Z value: ";
    std::cin>>zValue;

    double zIncrementValue;
    std::cout<<"Enter Z increment value: ";
    std::cin>>zIncrementValue;

    while (std::getline(inFile, line)){
        size_t pos = line.find('Z');
        
        while (pos != std::string::npos){
            std::string afterZ = line.substr(pos + 1);
            
            std::istringstream iss(afterZ);
            double tempZ;
            if (iss >> tempZ){
                std::string newZValue = "Z" + std::to_string(zValue);
                line.replace(pos, afterZ.find_first_of(' '), newZValue);
                zValue += zIncrementValue;
                break;
            }
            pos = line.find('Z', pos + 1);
        }
        outFile << line << std::endl;
    }

    inFile.close();  
    outFile.close();  
}