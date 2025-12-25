#include "node.h"
node::node(double prob, int symb): probability(prob) , symbol(symb) , left(nullptr) , right(nullptr) {}



void splitNodes(std::vector<node*>& nodes, std::vector<node*>& leftGroup , std::vector<node*>& rightGroup)
{
    auto compare = [](node* a , node* b) {return a->probability > b->probability;};
    std::sort(nodes.begin(), nodes.end(),compare);
    
    if(nodes.empty()) return;

;

    double hungred_percent_prob = 0;
    for(auto node : nodes)
    {
        hungred_percent_prob+=node->probability;
    }

    size_t bestSplitIndex = 0;
    double best_different = hungred_percent_prob;
    double currentsum = 0;

    for(size_t index = 0; index < nodes.size()-1;index++)
    {
        currentsum+=nodes[index]->probability;
        double rightsum = hungred_percent_prob-currentsum;

         double diff = std::abs(rightsum - currentsum);

        if(diff < best_different)
        {
            best_different = diff;
            bestSplitIndex = index;
        }

    

       
        
    }      
    
    for(size_t index = 0; index < nodes.size();index++)
        {
            if(index == bestSplitIndex)
            {
                rightGroup.push_back(nodes[index]);
            }
            else
            {
                leftGroup.push_back(nodes[index]);
            }
        }
    
 
}

node* building_tree(std::vector<node*>& nodes)
{
    
    if(nodes.size() == 1)
    {
        return nodes[0];
    }
    std::vector<node*> rightGroup , leftGroup;
    splitNodes(nodes,leftGroup,rightGroup);

    node* parent = new node(0,-1);

    parent -> left = building_tree(leftGroup);
    parent -> right = building_tree(rightGroup);

    parent -> probability = 0;

    if(parent->left != nullptr)
    {
        parent->probability+= parent->left->probability;
    }

    if(parent -> right != nullptr)
    {
        parent -> probability+= parent->right->probability;
    }

    return parent;
}

void counting_avr_len(node* root, double& avrLength)
{
    if(!root) return;
   
    if(root-> symbol != -1)
    {
        avrLength+= root->probability* root-> code.size();
        return;
    }

    counting_avr_len(root->left,avrLength);
    counting_avr_len(root->right,avrLength);

    
}

double counting_entropy(std::vector<node*> nodes)
{
    double entropy = 0;
    
    for(auto node: nodes)
    {
        entropy +=  (-1)*(node->probability * log2(node->probability));
    }

    return entropy;
}

void presenting(node* root)
{
    if(root->symbol != -1)
    {
        std::cout << root->probability << " " << root->code << std::endl;
        return;
    }

    presenting(root->left);
    presenting(root -> right);

}

void generateCodes(node* root, std::string code)
{
    if(!root) return;
    
    if(root->symbol != -1) {
        root->code = code;
        return;
    }
    
    generateCodes(root->left, code + "0");
    generateCodes(root->right, code + "1");
}