#pragma once

#include <string>

double add(double a, double b);

void 
    savePrologue        (
                                  std::string* inputFileName, 
                                  std::string* outputFileName, 
                                  std::string* pattern
                        );

void 
    extractFromMeshToEnd(
                            const std::string* inputFileName, 
                                  std::string* outputFileName, 
                                  int          targetLayer
                        );

void 
    appendFiles         (
                                  std::string* epilogueFile, 
                                  std::string* prologueFile, 
                                  std::string* combinedFile
                        );

void 
    updateZValues       (
                                  std::string* inputFile, 
                                  std::string* outputFile
                        );


