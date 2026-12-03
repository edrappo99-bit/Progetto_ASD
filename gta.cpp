#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

#include <stack> 
using namespace std;


struct Nodo{
    bool visited = false;
    vector<int> adj;

    int add_Adj(int x){
        adj.push_back(x);
    }
};

struct Consegna {
    int partenza;
    int arrivo;
};

/*qua contiamo i varchi che attraversiamo, dobbiamo però
sapere quali sono i varchi, quindi li dobbiamo trovare e metterli da
qialche parte (penagos propone stag(ck)).

*/
int deliver(vector<Nodo> grafo, int partenza, int arrivo, int counter = 0){
    Nodo start = grafo[partenza];
    for(int i : grafo[partenza].adj){
        if(i==arrivo){
                                            //ok :);
        }
        else{
            grafo[i].adj.erase(remove(grafo[i].adj.begin(), grafo[i].adj.end(), partenza),
                               grafo[i].adj.end());
            deliver(grafo, i, arrivo);
        }
    }
}

void salva_archi_ciclo(vector <Nodo> Grafo, vector<int,int> & archi_cicli){
    
} 


int main(){
    ifstream in ("inpput.txt");

    int N, M, P;
    int U, V;

    in>>N>>M>>P;
    
    vector<Nodo> grafo (N);
    
    vector<Consegna> consegne (P);
    
    vector <int,int> archi_cicli;

    for (int i=0; i< M ; i++){
        in>>U>>V;
        grafo[U].add_Adj(V);
        grafo[V].add_Adj(U);
    }

    for (int i=0; i<P; i++){
        in>>consegne[i].partenza>>consegne[i].arrivo;
    }


    in.close();
    


    return 0;
}