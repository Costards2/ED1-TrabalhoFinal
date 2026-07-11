#include <iostream>
#include <fstream>
#include <string>
#include <ctype.h>

using namespace std;

class nodo{
    public:
    string tipo;
    string texto;
    nodo *nao, *sim;
};

class Arvore{
    public:
    nodo * raiz;

    // Metodos

    Lista percorrer(nodo *raiz);

    void criar(ifstream arq);
};

nodo* Arvore::criar(ifstream arq){

    //checa pra ver se o arq abriu realmente
    if(!arq.is_open()) return nullptr;

    string tipo;

    //checa se o arquivo ta terminou
    if(!getline(arq, tipo, ';'))return nullptr;
    
    // checa se é um nó ou folha()
    if(tipo == "null") return nullptr;

    //criando um novo nó
    nodo* novo = new nodo();

    novo->tipo = tipo[0];
    getline(arq, novo->pergunta);

    novo->nao = criar();
    novo->sim = criar();

}

Lista Arvore::percorrer(nodo *raiz){

    system("cls");
    char op;
    cout << "----Montando suas preferencias-----" << endl << endl;
    cout << "N - Nao"<< endl;
    cout << "S - Sim"<< endl << endl;

    //percorre arvore de acordo com escolhas do usuario
    while(raiz->tipo == 'P'){
        
        //até chegar a folha com as informações
        cout << raiz->texto << endl;
        cin >> op;
        if (islower(op))
            op =toupper(op);

        switch(op){
            case 'N':
                raiz = raiz->nao;
                break;
            case 'S':
                raiz = raiz->sim;
                break;
            default:
                cout << "Por favor responda 'N' ou 'S'" << endl;
                system("pause");
                break;

        }
    }

    //aq eu chamaria um metodo que monte a lista, passando as informações do texto da folha e retornaria ela
}