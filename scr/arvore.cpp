#include <iostream>
#include <fstream>
#include <string>
#include <ctype.h>
#include "../includes/ListaCatalogo.hpp" // Incluído para reconhecer a lista do seu projeto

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

    ListaCatalogo percorrer(nodo *raiz);

    nodo* criar(ifstream& arq);
};

nodo* Arvore::criar(ifstream& arq){

    //checa pra ver se o arq abriu realmente
    if(!arq.is_open()) return nullptr;

    string tipo;

    //checa se o arquivo terminou
    if(!getline(arq, tipo, ';')) return nullptr;
    
    // checa se é um nó ou folha
    if(tipo == "null") return nullptr;

    //criando um novo nó
    nodo* novo = new nodo();

    novo->tipo = tipo[0];
    
    getline(arq, novo->texto); 

    // Na recursão, você precisa passar o arquivo 'arq' de volta como argumento
    novo->nao = criar(arq);
    novo->sim = criar(arq);

    return novo; // Adicionado o retorno do nó criado
}

// Retorno alterado para ListaCatalogo
ListaCatalogo Arvore::percorrer(nodo *raiz){

    system("cls");
    char op;
    cout << "----Montando suas preferencias-----" << endl << endl;
    cout << "N - Nao"<< endl;
    cout << "S - Sim"<< endl << endl;

    //percorre arvore de acordo com escolhas do usuario
    // Como tipo é uma string, comparamos usando aspas duplas "P"
    while(raiz != nullptr && raiz->tipo == "P"){
        
        //até chegar a folha com as informações
        cout << raiz->texto << endl;
        cin >> op;
        if (islower(op))
            op = toupper(op);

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

    // Instancia uma lista vazia para o retorno não quebrar a assinatura da função
    ListaCatalogo listaFiltrada;
    
    // aq eu chamaria um metodo que monte a lista, passando as informações do texto da folha e retornaria ela
    
    return listaFiltrada; 
}