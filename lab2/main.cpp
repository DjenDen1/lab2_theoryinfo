#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
#include <string>
#include "node.h"
#include "mathnodes.h"


int main() {
    std::vector<Node*> nodes = {
        new Node(0.25, 1),
        new Node(0.19, 2),
        new Node(0.15, 3),
        new Node(0.11, 4),
        new Node(0.09, 5),
        new Node(0.09, 6),
        new Node(0.07, 7),
        new Node(0.05, 8),
    };

     

    std::vector<double> probabilities;
    for (auto node : nodes) {
        probabilities.push_back(node->probability);
    }

   


    Node* root = buildShannonFanoTreeRecursive(nodes);


    std::cout<<std::endl;
    
    std::cout<<std::endl;
    double entropy = 0;
    double averageLength = 0;
    std::cout << "Кодовые комбинации:\n";
    generateCodes(root, "", averageLength);
    countingEntropy(probabilities,entropy);
    std::cout << "Средняя длина кода: " << averageLength << std::endl;
    countingRedundancy(entropy, averageLength);

    return 0;
}
