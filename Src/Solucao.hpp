#pragma once
#include"Data.h"
#include<vector>

using namespace std;
typedef struct Node Node;

struct Node {
    
    vector<pair<int,int>>arcos_proibidos; // Lista de arcos proibidos no NO
    vector<vector<int>>subtours;
    double lower_bound;
    int escolhido; // Indice do menos Subtour
    bool viavel; // Indica se a solução do AP_tsp é viável
    void update_node(Node* node);
};

