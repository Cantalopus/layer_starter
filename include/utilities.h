#pragma once

#include <string>

double add(double a, double b);

void 
    savePrologue        (
                                  std::string*, 
                                  std::string*, 
                                  std::string*
                        );

void 
    extractFromMeshToEnd(
                            const std::string*, 
                                  std::string*, 
                                  int
                        );

void 
    appendFiles         (
                                  std::string*, 
                                  std::string*, 
                                  std::string*
                        );

void 
    updateZValues       (
                                  std::string*, 
                                  std::string*
                        );


