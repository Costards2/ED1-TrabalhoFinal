#include "../includes/Arvore.hpp"
#include "../includes/ListaDupla.hpp"
#include "../includes/Lista.hpp"
#include <string>
#include <sstream>
#include <iostream>

using namespace std;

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

// Reconstrói a árvore de forma recursiva vinda do arquivo txt
nodo* Arvore::criar(ifstream& arq){

    // Checa pra ver se o arq abriu realmente
    if(!arq.is_open()) return nullptr;

    string tipo;

    // Checa se o arquivo terminou
    if(!getline(arq, tipo, ';'))return nullptr;
    
    // Checa se é um nó vazio
    if(tipo == "null")return nullptr;

    // Criando um novo nó
    nodo* novo = new nodo();

    novo->tipo = tipo[0];
    getline(arq, novo->texto);

    novo->nao = criar(arq);
    novo->sim = criar(arq);

    return novo;
}

// Faz as perguntas do quiz navegando pelos ponteiros de acordo com o usuário
ListaDupla Arvore::percorrer(Lista &catalogo){

    nodo* atual = raiz;

    system("cls");
    char op;
    cout << "----Quiz de Recomendacao-----" << endl << endl;
    cout << "Responda com:" << endl;
    cout << "\tN - Nao"<< endl;
    cout << "\tS - Sim"<< endl << endl;

    // Percorre a árvore de acordo com as escolhas do usuário
    // até chegar na folha com as informações de preferência
    while(atual->tipo == 'P'){
        
        cout << atual->texto << endl;
        cin >> op;
        if (islower(op))
            op = toupper(op);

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

    // Converter: converte texto do atual para uma struct de preferencia
    // montarPref: Usa a struct pra montar a lista
    return montarPref(converter(atual), catalogo);
}

// Preenche a ListaDupla varrendo o catálogo original com os filtros da folha
ListaDupla Arvore::montarPref(Preferencia pref, Lista &catalogo){
    ListaDupla l;

    system("cls");
    cout << "Montando sua lista..." << endl;

    Nodo* atualCatalogo = catalogo.getCabeca();

    // Loop para passar filme por filme do catálogo bruto
    while (atualCatalogo != nullptr) {
        Conteudo midia = atualCatalogo->dado;

        // CORREÇÃO: Convertendo explicitamente os enums retornados para 'int' usando static_cast
        int midiaTipo = static_cast<int>(midia.getTipo());
        int midiaGenero = static_cast<int>(midia.getGenero());

        // Agora a comparação "int == int" funciona perfeitamente!
        if (midiaTipo == pref.idTipo && midiaGenero == pref.idGenero) {
            l.inserir(midia); // Insere na nossa lista dupla de recomendação
        }
        
        atualCatalogo = atualCatalogo->proximo; // Vai para o próximo item do catálogo
    }

    system("cls");
    cout << "Recomendando " << pref.texto << ":" << endl << endl;

    return l;
}

// Converte a linha de texto da folha em dados numéricos limpos
Preferencia Arvore::converter(nodo* atual){
    Preferencia pref;
    stringstream dado(atual->texto);
    string tipo, genero;
    
    // Lê cada parte do texto de atual separando por ";"
    getline(dado, pref.texto, ';');
    getline(dado, tipo, ';');
    getline(dado, genero);

    // Converte para int pq getline só lê string
    pref.idTipo = stoi(tipo);
    pref.idGenero = stoi(genero);

    return pref;
}