#include "../includes/Arvore.hpp"
#include <iostream>
#include <ctype.h>

using namespace std;

nodo* Arvore::criar(ifstream& arq) {
    // Checa pra ver se o arq abriu realmente
    if (!arq.is_open()) return nullptr;

    string tipo;

    // Checa se o arquivo terminou
    if (!getline(arq, tipo, ';')) return nullptr;
    
    // Checa se é um nó ou folha
    if (tipo == "null") return nullptr;

    // Criando um novo nó
    nodo* novo = new nodo();
    novo->tipo = tipo[0];
    
    getline(arq, novo->texto); 

    // Na recursão, passa o arquivo 'arq' de volta como argumento
    novo->nao = criar(arq);
    novo->sim = criar(arq);

    return novo; 
}

ListaCatalogo Arvore::percorrer(nodo* raiz) {
    system("cls");
    char op;
    cout << "----Montando suas preferencias-----\n\n"
         << "N - Nao\n"
         << "S - Sim\n\n"
         << "--Resposta: ";

    // Percorre a árvore de acordo com as escolhas do usuário
    while (raiz != nullptr && raiz->tipo == "P") {
        // Até chegar à folha com as informações
        cout << raiz->texto << endl;
        cin >> op;
        if (islower(op))
            op = toupper(op);

        switch (op) {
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

    // Instancia a lista para o retorno não quebrar a assinatura da função
    ListaCatalogo listaFiltrada;
    
    // Aqui você chamará o método que monta a lista filtrada usando o raiz->texto da folha
    
    return listaFiltrada; 
}