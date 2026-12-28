#include<iostream>
#include"Solucao.hpp"
#include"algoritmo-hungaro/src/Data.h"
#include"algoritmo-hungaro/src/hungarian.h"
#include<list>

using namespace std;

int main(int argc, char** argv){

    //Inicialização e parâmetros globais
    Data data(argc,argv[1]);
    data.read();
    int n = data.getDimension();
    double **cost = new double*[n];
	for (size_t i = 0; i < n; i++) {
		cost[i] = new double[n];
		for (size_t j = 0; j < n; j++) {
			cost[i][j] = data.getDistance(i + 1, j + 1);
		}
	}
    hungarian_problem_t p;
    int mode = HUNGARIAN_MODE_MINIMIZE_COST;
    hungarian_init(&p,cost,n,n,mode);

    // Rotina do BnB

    Node raiz ;
    raiz.update_node(p);

    list<Node> tree;
    tree.push_back(raiz);

    double upper_bound = (argc > 2) ? stod(argv[2]) : 99999999;

    while(!tree.empty()){
        // DFS -> tree.back()
        // BFS -> tree.front()
        Node node = tree.back(); 
        tree.pop_back();
        if(node.lower_bound >= upper_bound) continue;
        if(node.viavel){
            if(node.lower_bound < upper_bound){
                upper_bound = node.lower_bound;
            }continue;
        }
        vector<int>& s = node.subtours[node.escolhido]; 
        for(int i = 0;i<s.size();i++){
            Node no;
            no.arcos_proibidos = node.arcos_proibidos; // Passa para o filho a lista de proibidos
            pair<int,int> arco_proibido = {
                s[i],
                s[(i+1)% s.size()]
            };
            no.arcos_proibidos.push_back(arco_proibido);
            no.update_node(p);

            if(no.lower_bound < upper_bound){
                tree.push_back(no);
            }
            

        }

    }
    cout <<upper_bound<<endl;


    return 0;
}