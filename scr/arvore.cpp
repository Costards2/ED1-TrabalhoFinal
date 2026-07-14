#include "../includes/Arvore.hpp"
#include "../includes/ListaDupla.hpp"
#include "../includes/Lista.hpp"
#include <string>
#include <sstream>
#include <iostream>


typedef struct Preferencia{
    int idTipo, idGenero;
    string texto;
}Preferencia;

// Construtor: Abre o arquivo e chama o criar para iniciar a raiz
Arvore::Arvore() {
    ifstream arq;
    arq.open("data/nosArvores.txt");
    if (arq.is_open()) {
        this->raiz = criar(arq);
        arq.close();
    } else {
        this->raiz = nullptr;
        cout << "Erro ao abrir o arquivo da arvore!" << endl;
    }
}


nodo* Arvore::criar(ifstream& arq){

    //checa pra ver se o arq abriu realmente
    if(!arq.is_open()) return nullptr;

    string tipo;

    //checa se o arquivo ta terminou
    if(!getline(arq, tipo, ';'))return nullptr;
    
    // checa se é um nó ou folha()
    if(tipo == "null")return nullptr;

    //criando um novo nó
    nodo* novo = new nodo();

    novo->tipo = tipo[0];
    getline(arq, novo->texto);

    novo->nao = criar(arq);
    novo->sim = criar(arq);

    return novo;

}

ListaDupla Arvore::percorrer(Lista &catalogo){

    nodo* atual = raiz;

    system("cls");
    char op;
    cout << "----Quiz de Recomendacao-----" << endl << endl;
    cout << "Responda com:" << endl;
    cout << "\tN - Nao"<< endl;
    cout << "\tS - Sim"<< endl << endl;

    //percorre arvore de acordo com escolhas do usuario
    //até chegar a folha com as informações de preferencia
    while(atual->tipo == 'P'){
        
        cout << atual->texto << endl;
        cin >> op;
        if (islower(op))
            op =toupper(op);

        switch(op){
            case 'N':
                atual = atual->nao;
                break;
            case 'S':
                atual = atual->sim;
                break;
            default:
                cout << "Por favor, responda 'N' ou 'S'" << endl;
                system("pause");
                break;

        }
    }

    //Converter: converte texto do atual para uma struct de preferencia
    //montarPref: Usa a struct pra montar a lista
    return montarPref(converter(atual), catalogo);
}

ListaDupla montarPref(Preferencia pref, Lista &catalogo){
    ListaDupla l;

    system("cls");
    cout << "Montando sua lista..." << endl;

    //Aqui percorrer o catalogo e verificar se atributos dos conteudos batem
    // e inserir em "l" os que satisfazem as infos de "pref", exceto texto.

    system("cls");
    cout << "Recomendando " << pref.texto << ":" <<endl<<endl;

    return l;
}

Preferencia converter(nodo* atual){
    Preferencia pref;
    stringstream dado(atual->texto);
    string tipo, genero;
    
    //Lê cada parte do texto de atual separando por ";"
    getline(dado, pref.texto, ';');
    getline(dado, tipo, ';');
    getline(dado, genero);

    //Converte para int pq getline só lê string
    pref.idTipo = stoi(tipo);
    pref.idGenero = stoi(genero);

    return pref;
}