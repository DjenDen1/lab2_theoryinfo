#ifndef MATHNODES_H
#define MATHNODES_H

#include "node.h"
#include <string>
#include <iostream>
#include <cmath>
void generateCodes(Node* node, std::string code, double& avgLen);
void countingEntropy(std::vector<double> probabilities, double& entropy);
void countingEntropy1(std::vector<double> nodes);
void countingRedundancy(double& entropy, double& avgLen);



#endif