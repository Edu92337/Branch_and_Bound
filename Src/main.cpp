#include<iostream>
#include"Solucao.hpp"
#include"algoritmo-hungaro/src/Data.h"
#include"algoritmo-hungaro/src/hungarian.h"
#include<list>
#include<queue>
#include<string>
#include<chrono>

using namespace std;

// Uso: ./bnb <instancia> <modo> [upper_bound]
// modo 0 = DFS, 1 = BFS, 2 = BBS
enum Modo { DFS = 0, BFS = 1, BBS = 2 };

// BBS: o topo da priority_queue é o nó com menor lower_bound
struct MaiorLowerBound {
    bool operator()(const Node& a, const Node& b) const {
        return a.lower_bound > b.lower_bound;
    }
};

int main(int argc, char** argv){

    //Inicialização e parâmetros globais
    Data data(argc,argv[1]);
    string arg_modo = (argc > 2) ? argv[2] : "";
    if(arg_modo != "0" && arg_modo != "1" && arg_modo != "2"){
        cerr << "Uso: ./bnb <instancia> <modo> [upper_bound]" << endl;
        cerr << "modo: 0 = DFS, 1 = BFS, 2 = BBS" << endl;
        return 1;
    }
    int modo = stoi(arg_modo);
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
    auto inicio = chrono::steady_clock::now();

    Node raiz ;
    raiz.update_node(p);

    list<Node> tree; // Usada no DFS e no BFS
    priority_queue<Node, vector<Node>, MaiorLowerBound> fila; // Usada no BBS
    if(modo == BBS) fila.push(raiz);
    else tree.push_back(raiz);

    double upper_bound = (argc > 3) ? stod(argv[3]) : 99999999;

    while(!tree.empty() || !fila.empty()){
        // DFS -> tree.back()
        // BFS -> tree.front()
        // BBS -> fila.top()
        Node node;
        if(modo == DFS){
            node = tree.back();
            tree.pop_back();
        }else if(modo == BFS){
            node = tree.front();
            tree.pop_front();
        }else{
            node = fila.top();
            fila.pop();
        }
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
                if(modo == BBS) fila.push(no);
                else tree.push_back(no);
            }
            

        }

    }
    chrono::duration<double> tempo = chrono::steady_clock::now() - inicio;

    cout <<upper_bound<<endl;
    cout << "Tempo: " << tempo.count() << " s" << endl;


    return 0;
}