#include "node.h"
Node::Node(double prob, int sym) : probability(prob), symbol(sym), left(nullptr), right(nullptr) {}
Node3::Node3(double prob,int sym, std::string sml1 ): probability(prob),symbol(sym),sml(sml1),left(nullptr),right(nullptr) {}
Node* buildHuffmanTree(std::vector<Node*>& nodes) {
    auto compare = [](Node* a, Node* b) { return a->probability < b->probability; };

    while (nodes.size() > 1) {
        std::sort(nodes.begin(), nodes.end(), compare);

        Node* left = nodes[0];
        Node* right = nodes[1];

        Node* parent = new Node(left->probability + right->probability, -1);
        parent->left = left;
        parent->right = right;

        nodes.erase(nodes.begin(), nodes.begin() + 2);
        nodes.push_back(parent);
    }

    return nodes[0];
}


std::vector<Node3*> buildnode3(std::vector<Node*>& nodes, std::vector<std::string>& simbols)
{
    int newsymbol = 1;
    std::vector<Node3*> nodes3;
    int sizenodes = nodes.size();
    
    std::cout << "Генерация блоков из " << sizenodes << " символов:" << std::endl;
    
    for(int i = 0; i < sizenodes; i++)
    {
        for(int o = 0; o < sizenodes; o++)
        {
            for(int p = 0; p < sizenodes; p++)
            {
                double newprob = nodes[i]->probability * nodes[o]->probability * nodes[p]->probability;
                std::string newsimbol = simbols[i] + simbols[o] + simbols[p];
                Node3* element = new Node3(newprob, newsymbol, newsimbol);
                nodes3.push_back(element);
                
                std::cout << "Блок " << newsymbol << ": " << newsimbol << ", p = " << newprob << std::endl;
                newsymbol++;
            }
        }
    }
    
    std::cout << "Всего блоков создано: " << nodes3.size() << std::endl;
    return nodes3;
}

void splitNodes(std::vector<Node*>& nodes, std::vector<Node*>& leftGroup, std::vector<Node*>& rightGroup)
{
    if(nodes.empty()) return;

   
    auto compare = [](Node* a, Node* b) { return a->probability > b->probability; };
    std::sort(nodes.begin(), nodes.end(), compare);
    
    double totalProb = 0;
    for(auto node : nodes) {
        totalProb += node->probability;
    }

    double bestDiff = totalProb; 
    double currentSum = 0;
    size_t bestSplitIndex = 0;

    for(size_t i = 0; i < nodes.size() - 1; i++) {
        currentSum += nodes[i]->probability;
        double rightSum = totalProb - currentSum;
        double diff = std::abs(currentSum - rightSum);
        
        if(diff < bestDiff) {
            bestDiff = diff;
            bestSplitIndex = i;
        }
        
        
        
    }

   
    for(size_t i = 0; i < nodes.size(); i++) {
        if(i <= bestSplitIndex) {
            leftGroup.push_back(nodes[i]);
        } else {
            rightGroup.push_back(nodes[i]);
        }
    }
}

void splitNodes3(std::vector<Node3*>& nodes, std::vector<Node3*> leftGroup,std::vector<Node3*> rightGroup)
{
    if(nodes.empty()) return;

    auto compare = [](Node3* a , Node3* b) {return a->probability >  b->probability;};
    splitNodes3(nodes, leftGroup, rightGroup);

    Node* parent = new Node(0,-1);

    parent -> left = buildShannonFanoTreeRecursive(leftGroup);
    parent -> right = buildShannonFanoTreeRecursive(rightGroup);

    if(parent->left) parent -> probability+=parent->left->probability;
    if(parent->right) parent -> probability+=parent -> right-> probability;

    return parent;
}
/*
Node* buildShannonFanoTreeRecursive1_2(std::vector<Node*>& nodes)
{
       if(nodes.size() == 1 )
    {
        return nodes[0];
    }

    
    std::vector<Node*> leftGroup, rightGroup;
    splitNodes(nodes,leftGroup,rightGroup);

    int leftSUM = 0;
    int rightSUM = 0;

    for(auto node : leftGroup)
    {
        leftSUM+=node ->probability;

    }

    for(auto node: rightGroup)
    {
        rightSUM += node->probability;
    }

    Node* left = new Node(leftSUM, 0);
    left -> left = buildShannonFanoTreeRecursive1_2(leftGroup);
    left -> right = buildShannonFanoTreeRecursive1_2(rightGroup);
    
    Node* right = new Node(rightSUM,0);
    right -> left = buildShannonFanoTreeRecursive1_2(leftGroup);
    right -> right = buildShannonFanoTreeRecursive1_2(rightGroup);
    
    Node* parent = new Node(left->probability + right->probability, -1);

    
    
}
*/