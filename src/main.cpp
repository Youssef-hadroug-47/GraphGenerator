#include <cstddef>
#include <iostream>
#include <random>
#include <vector>
#include <fstream>
#include <unordered_map>

using namespace std;

#define MAX_GRAPH_LENGTH  100

struct node {
    int val;
    vector<node*> next;
};

// link a new node to an existing vector  
node* sonInsertion(node* base , int val){
    node * nextNode = new node(); 
    nextNode->val = val;
    base->next.push_back(nextNode);
    return nextNode;
}

// Link an existing node to a new vector
node* circularInsertion(node* pointingTo , node* pointedTo, int val){
    node* nextNode = new node();
    nextNode->val = val;
    nextNode->next.push_back(pointingTo);
    pointedTo->next.push_back(nextNode);
    return nextNode;
}
// Generate a random number 
int random_int(int x) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0,x);

    return dist(gen);
}

// Checks if a val exists in the graph
bool isInGraph (const vector<node*>& graph , int x ){
    for (auto n : graph){
        if (n->val == x )
            return true;
    }
    return false;
}

// Generate a Graph
vector<node*> generateGraph(node* graph, int graphLength){
    vector<node*> nodes; 
    nodes.push_back(graph) ;
    size_t i = 1;
    while(i<graphLength){
        // randomly decides whether the new node will be in a next vector of another node or its own vector will get an existing node
        // "in" or 0 means it will be added to a random next vector , out or "1" means else   
        const string urne = "0001";
        int insertion_mode = urne[random_int(urne.size()-1)] - '0';
        
        // if the node will be added to a new vector's node ignore the root node
        int idx = random_int(nodes.size()-1) ;

        int val ;
        do{
            val = random_int(graphLength);
        }while(isInGraph(nodes, val)); 
        
        node* newNode ;
        switch (insertion_mode) {
            case 0:
                newNode = sonInsertion(nodes[idx],val);
                break;
            case 1:
                int idx2 = random_int(nodes.size()-1);
                newNode = circularInsertion(nodes[idx] ,nodes[idx2] ,val);
                break;
        }
        nodes.push_back(newNode);
        i++;
    }
    return nodes;
}

// Create Graph
node* graphCreation(int graphLength){
    node* newNode = new node();
    int val = random_int(graphLength);
    newNode->val = val;
    return newNode;
}

//delete a graph 
inline void deleteGraph(const vector<node*>& nodes){
    for (auto it = nodes.rbegin() ; it != nodes.rend() ; it ++)
        delete *it; 
}


// export graph to DOT
void exportDOT(const vector<node*>& nodes) {
    ofstream file("graph.dot");
    unordered_map<node*, int> id;

    for (size_t i = 0; i < nodes.size(); ++i)
        id[nodes[i]] = i;

    file << "digraph G {\n";

    for (size_t i = 0; i < nodes.size(); ++i) {
        file << "  " << i << " [label=\""
             << nodes[i]->val << "\"];\n";

        for (auto* n : nodes[i]->next) {
            file << "  " << i << " -> " << id[n] << ";\n";
        }
    }

    file << "}\n";
}



int main(){ 

    int graphLength ;
    do{ 
        cout << "Give the graph'length :";
        cin >> graphLength;
    }while(graphLength <= 0);
     
    graphLength = ( graphLength > MAX_GRAPH_LENGTH ) ?
        MAX_GRAPH_LENGTH :
        graphLength;
    node* graph = graphCreation(graphLength);

    vector<node*> nodes = generateGraph(graph , graphLength);
    exportDOT(nodes);
    deleteGraph(nodes);
    return 0;
}

