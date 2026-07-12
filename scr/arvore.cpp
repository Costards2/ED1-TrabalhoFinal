#include "../includes/Arvore.hpp"
#include <iostream>
#include <ctype.h>

using namespace std;

// Construtor explícito adicionado para sanar o erro de linker
Arvore::Arvore() {
    raiz = nullptr;
}

nodo* Arvore::criar(ifstream& arq) {
    if (!arq.is_open()) return nullptr;

    string tipo;

    if (!getline(arq, tipo, ';')) return nullptr;
    if (tipo == "null") return nullptr;

    nodo* novo = new nodo();
    novo->tipo = tipo[0];
    
    getline(arq, novo->texto); 

    // Chamadas recursivas corretas passando a referência do arquivo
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

    while (raiz != nullptr && raiz->tipo == "P") {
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

    ListaCatalogo listaFiltrada;
    // Aqui você chamará o método que monta a lista filtrada usando o raiz->texto da folha
    return listaFiltrada; 
}