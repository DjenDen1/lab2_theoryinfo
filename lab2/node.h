#ifndef NODE_H
#define NODE_H

#include <vector>
#include <algorithm>
#include <string>
#include <iostream>
#include <cstdlib>
struct Node {
    double probability;
    int symbol; // -1 если это внутренний узел
    Node* left;
    Node* right;

    Node(double prob, int sym);
};
struct Node3 {
    double probability;
    std::string sml;
    int symbol;
    Node3* left;
    Node3* right;
   
    Node3(double prob, int sym , std::string sml1);
};

std::vector<Node3*> buildNode3(std::vector<Node*>& nodes , std::vector<std::string>& simbols);
Node* buildShannonFanoTreeRecursive(std::vector<Node*>& nodes);
Node* buildHuffmanTree(std::vector<Node*>& nodes);
Node* buildShannonFanoTree(std::vector<Node*>& nodes);
Node* buildShannonFanoTreeRecursive1_2(std::vector<Node*>& nodes);
void splitNodes3(std::vector<Node3*>& nodes, std::vector<Node3*> leftGroup,std::vector<Node3*> rightGroup);
#endif