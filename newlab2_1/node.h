#ifndef NODE_H
#define NODE_H

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>

struct node
{
    double probability;
    int symbol;
    std::string code;
    node* left;
    node* right;
    char s;
    node(double prob, int symb);
};

void splitNodes(std::vector<node*>& nodes, std::vector<node*>& leftGroup, std::vector<node*>& rightGroup);
node* building_tree(std::vector<node*>& nodes);
void generateCodes(node* root, std::string code = "");
double counting_entropy(const std::vector<node*>& nodes);
void counting_avr_len(node* root, double& avrLength);
void presenting(node* root);


std::vector<node*> buildnode5(std::vector<node*> nodes, std::vector<node*> nodes_5block = {});
std::vector<node*> buildnode4(std::vector<node*> nodes, std::vector<node*> nodes_4block = {});
std::vector<node*> buildnode3(std::vector<node*> nodes, std::vector<node*> nodes_3block = {});
std::vector<node*> buildnode2(std::vector<node*> nodes, std::vector<node*> nodes_2block = {});

#endif