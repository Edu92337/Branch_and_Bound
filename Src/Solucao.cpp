#include<iostream>
#include<vector>
#include"Solucao.hpp"
#include"algoritmo-hungaro/src/hungarian.h"
#include"Utils/utils.cpp"

using namespace std;


void Node::update_node(Node* node){
    hungarian_problem_t p;
    vector<vector<int>>subtours;
    int n = p.num_cols;
    //Atualiza arcos proibidos;
    for(auto [i,j] : node->arcos_proibidos){
        p.cost[i][j] = 99999999;
    }
    // Falta arrumar essa matriz de custos,como ela ta sendo passada pelo codigo
    // Só deve passar uma vez, não precisa sobrecarregar abrindo ela várias vezes
    // Pensar onde colocar !
    
    //double** cost = p.cost;
    int mode = HUNGARIAN_MODE_MINIMIZE_COST;
    hungarian_init(&p,cost,n,n,mode);

    node->lower_bound = hungarian_solve(&p);
    subtours = componentes(p);

    node->subtours = subtours;
    node->escolhido = 0; // Está ordenado do menor para o maior -> 0 é semopre o menor
    node->viavel = solucao_viavel(p);
}