#include <iostream>
#include "node.h"
int main()
{
    std::vector<node*> nodes = 
    {
         new node(0.25, 1),  // z1
        new node(0.19, 2),  // z2
        new node(0.15, 3),  // z3
        new node(0.11, 4),  // z4
        new node(0.09, 5),  // z5
        new node(0.09, 6),  // z6
        new node(0.07, 7),  // z7
        new node(0.05, 8),  // z8
    };

    double entropy = counting_entropy(nodes);
    std::cout << "entropy: " << entropy << std::endl;
     
    node* root =  building_tree(nodes);

    std::string code;

     generateCodes(root,code);

    double  avrLength = 0;
    counting_avr_len(root, avrLength);

    std::cout << "average len: " << avrLength << std::endl;

    double redundancy = avrLength - entropy;

    std::cout << "redundancy : " << redundancy << std::endl;

    presenting(root);




    return 0;
}