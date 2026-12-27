#include<iostream>
#include <vector>
#include<stack>
#include<algorithm>
#include "algoritmo-hungaro/src/hungarian.h"

using namespace std;

void dfs(int v,int** matriz,vector<bool>& visitados,vector<int>& comp,int n) {
    visitados[v] = true;
    comp.push_back(v);
    for (int u = 0; u < n; u++) {
        if (matriz[v][u] == 1 && !visitados[u]){
            dfs(u, matriz, visitados, comp, n);
        }
    }
}

vector<vector<int>> componentes(hungarian_problem_t& p){
    // Se componentes.size() > 1 => Tem Subtours
    int n = p.num_rows;
    vector<bool> visitados(n,false);
    vector<vector<int>> componentes;
    for(int i = 0;i<n;i++){
        if(!visitados[i]){
            vector<int>comp;
            dfs(i,p.assignment,visitados,comp,n);
            componentes.push_back(comp);
        }
    }
    sort(componentes.begin(),componentes.end(),
        [](vector<int>& a, vector<int>& b){ 
            return a.size() < b.size();
        }
    );
    return componentes;
}

vector<pair<int,int>> arcos(const vector<int>& comp) {
    vector<pair<int,int>> a;
    for (int i = 0; i < comp.size(); i++)
        a.push_back({comp[i], comp[(i + 1) % comp.size()]});
    return a;
}


bool solucao_viavel(hungarian_problem_t& p){
    // 1. Cada cidade é visitada uma única vez
    // 2. O caminho deve iniciar e terminar na mesma cidade
    vector<vector<int>>subtours = componentes(p);
    
}