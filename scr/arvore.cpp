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
    arq.open("data/nosArvore.txt");
    if (arq.is_open()) {
        this->raiz = criar(arq);
        arq.close();
    } else {
        this->raiz = nullptr;
        cout << "Erro ao abrir o arquivo da arvore!" << endl;
    }
}

// Reconstrói a árvore de forma recursiva vinda do arquivo txt
nodo* Arvore::criar(ifstream& arq) {
    if (!arq.is_open()) return nullptr;

    string tipo;
    if (!getline(arq, tipo, ';')) {
        return nullptr;
    }

    // --- LIMPEZA DE CARACTERES INVISÍVEIS ---
    // Remove qualquer '\r' ou '\n' que possa ter vindo na string 'tipo'
    while (!tipo.empty() && (tipo.back() == '\r' || tipo.back() == '\n')) {
        tipo.pop_back();
    }
    while (!tipo.empty() && (tipo.front() == '\r' || tipo.front() == '\n')) {
        tipo.erase(0, 1);
    }

    if (tipo == "null" || tipo.empty()) {

        return nullptr;
    }

    nodo* novo = new nodo();
    novo->tipo = tipo[0]; // Agora é 100% garantido que tipo[0] é apenas 'P' ou 'F'

    getline(arq, novo->texto);

    // Remove qualquer '\r' ou '\n' do final do texto da pergunta/folha
    while (!novo->texto.empty() && (novo->texto.back() == '\r' || novo->texto.back() == '\n')) {
        novo->texto.pop_back();
    }


    novo->nao = criar(arq);
    novo->sim = criar(arq);

    return novo;
}

// Faz as perguntas do quiz navegando pelos ponteiros de acordo com o usuário
void Arvore::percorrer(Lista &catalogo, ListaDupla &l){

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

        if (atual->sim == nullptr) {
            cout << ">>> AVISO: O ponteiro SIM de '" << atual->texto << "' eh NULL! Se voce responder S, vai travar." << endl;
        }
        if (atual->nao == nullptr) {
            cout << ">>> AVISO: O ponteiro NAO de '" << atual->texto << "' eh NULL! Se voce responder N, vai travar." << endl;
        }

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
    montarPref(converter(atual), catalogo, l);
}

// Preenche a ListaDupla varrendo o catálogo original com os filtros da folha
void Arvore::montarPref(Preferencia pref, Lista &catalogo, ListaDupla &l){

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

}

// Converte a linha de texto da folha em dados numéricos limpos
Preferencia Arvore::converter(nodo* atual){
    Preferencia pref;
    stringstream dado(atual->texto);
    string tipo, genero;

    // Lê cada parte do texto de atual separando por ";"
    getline(dado, pref.texto, ';');
    getline(dado, tipo, ';');
    getline(dado, genero, ';');

    // Remove qualquer '\r', '\n' ou espaço em branco que possa ter sobrado nas pontas
    while (!tipo.empty() && (tipo.back() == '\r' || tipo.back() == '\n' || tipo.back() == ' ')) {
        tipo.pop_back();
    }
    while (!genero.empty() && (genero.back() == '\r' || genero.back() == '\n' || genero.back() == ' ')) {
        genero.pop_back();
    }

    // Converte para int pq getline só lê string
    pref.idTipo = stoi(tipo);
    pref.idGenero = stoi(genero);

    return pref;
}
