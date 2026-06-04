#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#include "utilities.h"


int main(){

    std::string filePath = "/home/capts/layer_starter_tests/target_file.gcode";
    std::ifstream inputFile(filePath);
    
    if(!inputFile){
            std::cerr<<"Error: Could not open file!"<<" "<<filePath<<std::endl;
            return 1;
        }

    std::string alteredFilePath = ("/home/capts/layer_starter_tests/altered_file_path_1");
    std::string alteredFilePath_2 = ("/home/capts/layer_starter_tests/altered_file_path_2");

    std::ofstream outputFile(alteredFilePath);
    std::ofstream outputFile_2(alteredFilePath_2);
    
    if(!outputFile){
            std::cerr<<"Error: Unable to create output file."<<std::endl;
            return 1;
        }

    std::string pattern = "G1 F";

    savePrologue(&filePath, &alteredFilePath, &pattern);

    int targetLayer;
    std::cout<<"Enter start layer: ";
    std::cin>>targetLayer;

    extractFromMeshToEnd(&filePath, &alteredFilePath_2, targetLayer);
    
    std::vector<std::string>prologue; 
    std::string line;

    std::string combinedFileSufix;
    std::cout<<"File name: ";
    std::cin>>combinedFileSufix;
    std::string combinedFilePrefix = ("/home/capts/layer_starter_tests/");
    std::string combinedFileType = (".gcode");

    std::string combinedFile = ("/home/capts/layer_starter_tests/Whatever.txt"); // + combinedFileSufix + combinedFileType;
    std::string modFinal = ("/home/capts/layer_starter_tests/") + combinedFileSufix + combinedFileType;;

    // Append files
    appendFiles(&alteredFilePath, &alteredFilePath_2, &combinedFile);

    updateZValues(&combinedFile, &modFinal);

    std::cout << "Z values updated successfully!" << std::endl;   

    return 0;
}