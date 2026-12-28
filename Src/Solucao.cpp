#include<iostream>
#include<vector>
#include"Solucao.hpp"
#include"algoritmo-hungaro/src/hungarian.h"
#include"algoritmo-hungaro/src/Data.h"
#include"Utils/utils.cpp"

using namespace std;


void Node::update_node(hungarian_problem_t& p_original ){
    hungarian_problem_t p;
    p.cost = p_original.cost;
    vector<vector<int>>subtours;
    int n = p_original.num_cols;

    int mode = HUNGARIAN_MODE_MINIMIZE_COST;
    hungarian_init(&p,p.cost,n,n,mode);

    //Atualiza arcos proibidos;
    for(auto [i,j] : this->arcos_proibidos){
        p.cost[i][j] = 99999999;
    }

    this->lower_bound = hungarian_solve(&p);
    subtours = componentes(p);

    this->subtours = subtours;
    this->escolhido = 0; // Está ordenado do menor para o maior -> 0 é semopre o menor
    this->viavel = solucao_viavel(p);


    hungarian_free(&p);
}