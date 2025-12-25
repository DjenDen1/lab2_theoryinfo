#include "mathnodes.h"

void generateCodes(Node* node, std::string code, double& avgLen) {
    if (!node) return;

    
    if (!node->left && !node->right) {
        std::cout << "z" << node->symbol 
                  << ": p = " << node->probability 
                  << ", code = " << code 
                  << ", L = " << code.size() 
                  << std::endl;
        avgLen += node->probability * code.size();
    }

    generateCodes(node->left, code + "0", avgLen);
    generateCodes(node->right, code + "1", avgLen);
}

void countingEntropy(std::vector<double> probabilities, double& entropy)
{

    for (int i = 0; i < probabilities.size(); i++)
    {
        double p = probabilities[i];
        entropy -= p * log2(p);
        
    }
    std::cout << "Entropy: " << entropy << std::endl;
}

void countingRedundancy(double& entropy, double& avgLen)
{
    std::cout << "Redundancy: " << avgLen - entropy <<std::endl;
}