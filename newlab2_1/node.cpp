#include "node.h"

node::node(double prob, int symb): probability(prob), symbol(symb), code(""), left(nullptr), right(nullptr) {}

std::vector<node*> buildnode2(std::vector<node*> nodes,std::vector<node*> nodes_2block )
{
    
    int tagger = 0;

    for(size_t index_0 = 0; index_0 < nodes.size(); index_0++)
    {
        for(size_t index_1 = 0; index_1 < nodes.size();index_1++)
        {
            double probab = nodes[index_0]->probability*nodes[index_1]->probability;
            node* node_2block = new node(probab,tagger);

            nodes_2block.push_back(node_2block);
            tagger++;
        }
    }

    return nodes_2block;
}

std::vector<node*> buildnode5(std::vector<node*> nodes, std::vector<node*> nodes_5block)
{
    int tagger = 0;
    for(size_t index_0 = 0; index_0 < nodes.size();index_0++)
    {
        for(size_t index_1 = 0; index_1 < nodes.size();index_1++)
        {
            for(size_t index_2 = 0; index_2 < nodes.size(); index_2++ )
            {
                for(size_t index_3 = 0; index_3 < nodes.size();index_3++)
                {
                    for(size_t index_4 = 0; index_4 < nodes.size(); index_4++)
                    {
                        double probab = nodes[index_0]->probability*
                                        nodes[index_1]->probability*
                                        nodes[index_2]->probability*
                                        nodes[index_3]->probability*
                                        nodes[index_4]->probability;

                        node* node_5block = new node(probab,tagger);
                        nodes_5block.push_back(node_5block);
                        tagger++;
                    }

                }
            }
        }
    }

    return nodes_5block;
}

std::vector<node*> buildnode3(std::vector<node*> nodes, std::vector<node*> nodes_3block)
{
    int tagger = 0;
    for(size_t index_0 = 0; index_0 < nodes.size();index_0++)
    {
        for(size_t index_1 = 0; index_1 < nodes.size();index_1++)
        {
            for(size_t index_2 = 0; index_2 < nodes.size();index_2++)
            {
                double probab = nodes[index_0]->probability*
                                nodes[index_1]->probability*
                                nodes[index_2]->probability;
                node* node_3block = new node(probab,tagger);
                nodes_3block.push_back(node_3block);

                tagger++;


            }
        }
    }

    return nodes_3block;
}

std::vector<node*> buildnode4(std::vector<node*> nodes, std::vector<node*> nodes_4block)
{
    int tagger = 0;
    for(size_t index_0 = 0; index_0 < nodes.size();index_0++)
    {
        for(size_t index_1 = 0;index_1 < nodes.size(); index_1++)
        {
            for(size_t index_2 = 0; index_2 < nodes.size();index_2++)
            {
                for(size_t index_3 = 0; index_3 < nodes.size();index_3++)
                {
                    double probab = nodes[index_0]->probability*
                                    nodes[index_1]->probability*
                                    nodes[index_2]->probability*
                                    nodes[index_3]->probability;

                    node* node_4block = new node(probab, tagger);
                    nodes_4block.push_back(node_4block);

                    tagger++;
                }
            }
        }
    }

    return nodes_4block;
}

void splitNodes(std::vector<node*>& nodes, std::vector<node*>& leftGroup, std::vector<node*>& rightGroup)
{
    if(nodes.empty()) return;

    auto compare = [](node* a, node* b) { return a->probability < b->probability; };
    std::sort(nodes.begin(), nodes.end(), compare);

    double totalProb = 0;
    for(auto node : nodes) {
        totalProb += node->probability;
    }

    size_t bestSplitIndex = 0;
    double best_difference = totalProb;
    double currentSum = 0;

   
    for(size_t i = 0; i < nodes.size() - 1; i++) {
        currentSum += nodes[i]->probability;
        double rightSum = totalProb - currentSum;
        double diff = std::abs(currentSum - rightSum);

        if(diff < best_difference) {
            best_difference = diff;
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

node* building_tree(std::vector<node*>& nodes)
{
    if(nodes.size() == 1) {
        return nodes[0];
    }
    
    std::vector<node*> leftGroup, rightGroup;
    splitNodes(nodes, leftGroup, rightGroup);

    node* parent = new node(0, -1);
    parent->left = building_tree(leftGroup);
    parent->right = building_tree(rightGroup);

    parent->probability = 0;
    if(parent->left != nullptr) parent->probability += parent->left->probability;
    if(parent->right != nullptr) parent->probability += parent->right->probability;

    return parent;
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

double counting_entropy(const std::vector<node*>& nodes)
{
    double entropy = 0;
    for(auto node : nodes) {
        if(node->probability > 0) {
            entropy += node->probability * log2(node->probability);
        }
    }
    return -entropy;
}

void counting_avr_len(node* root, double& avrLength)
{
    if(!root) return;
    
    if(root->symbol != -1) {
        avrLength += root->probability * root->code.size();
        return;
    }

    counting_avr_len(root->left, avrLength);
    counting_avr_len(root->right, avrLength);
}

void presenting(node* root)
{
    if(!root) return;
    
    if(root->symbol != -1) {
        std::cout << "z" << root->symbol << ": p = " << root->probability 
                  << ", code = " << root->code << ", L = " << root->code.size() << std::endl;
        return;
    }

    presenting(root->left);
    presenting(root->right);
}