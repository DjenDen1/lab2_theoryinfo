#ifndef NODE_H
#define NODE_H

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <cmath>
struct node
{
    double probability;
    int symbol;
    std::string code;
    node* left;
    node* right;

    node(double prob , int symb);
};

void splitNodes(std::vector<node*>& nodes, std::vector<node*>& leftGroup , std::vector<node*>& rightGroup);
node* building_tree(std::vector<node*>& nodes);

double counting_entropy(std::vector<node*> nodes);

void counting_avr_len(node* root, double& avrLength);
void generateCodes(node* root, std::string code);
void presenting(node* root);
#endif