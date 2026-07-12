#include <iostream>
#include <fstream>
#include <string>
#include <cstring>

#include "../includes/Arvore.hpp"
#include "../includes/Conteudo.hpp"
#include "../includes/ListaCatalogo.hpp"
#include "../includes/RankingEstrelas.hpp"
#include "../includes/RankingVisualizacoes.hpp"
#include "../includes/Estatisticas.hpp"

using namespace std;

void menu_geral();
void menu_user();
void menu_adm();
bool validar_adm();
void cadastrar_filme();
void carregar_dados_iniciais(); 

Arvore quiz;
ListaCatalogo catalogo;
Estatisticas geradorEstatisticas; 

int main(){
    carregar_dados_iniciais();
    menu_geral();
    return 0;
}

void menu_geral() {
    int op = -1; 
    do {
        system("cls");
        cout << "\t\t--- MENU ---\n"
             << "1 - Menu usuario;\n"
             << "2 - Menu adm;\n"
             << "0 - Sair.\n\n"
             << "--Resposta: ";
        cin >> op;
        switch (op) {
            case 1: menu_user(); break;
            case 2:
                if (validar_adm()) menu_adm();
                else { cout << "Acesso negado\n"; system("pause"); }
                break;
            case 0: cout << "Saindo...\n"; break;
            default: cout << "\n\t\tOpcao invalida. Tente novamente.\n"; system("pause"); break;
        }
    } while (op != 0);
}

void menu_adm() {
    int op = -1;
    do {
        system("cls");
        cout << "\t\t--- MENU ADMINISTRADOR ---\n"
             << "1 - Cadastrar filmes;\n"
             << "2 - Ver Estatisticas do Sistema;\n" 
             << "0 - Voltar.\n\n"
             << "--Resposta: ";
        cin >> op;
        switch (op) {
            case 1: cadastrar_filme(); break;
            case 2: geradorEstatisticas.gerarRelatorioGeral(catalogo); system("pause"); break;
            case 0: break;
            default: cout << "\n\t\tOpcao invalida. Tente novamente.\n"; system("pause"); break;
        }
    } while (op != 0); 
}

bool validar_adm() {
    FILE* adm;
    char senha_adm[20];
    char senha[20];
    adm = fopen("cadastro_adms.bin", "rb");
    if (adm == NULL) {
        adm = fopen("cadastro_adms.bin", "wb");
        if (adm == NULL) { cout << "Problema para criar arquivo"; exit(1); }
        else {
            cout << "\t\t-- Registrando adm --\nSenha: "; cin >> senha;
            fwrite(&senha, sizeof(senha), 1, adm);
            cout << "\nAdm cadastrado, voltando ao menu geral.\n";
            fclose(adm); system("pause"); return true;
        }
    } else {
        cout << "\t\t-- Verificando ADM --\nSenha: "; cin >> senha;
        fread(&senha_adm, sizeof(senha_adm), 1, adm);
        fclose(adm);
        if (strcmp(senha, senha_adm) == 0) return true;
        else { cout << "\nSenha incorreta.\n"; return false; }
    }
}

void menu_user() {
    int op = -1;
    do {
        system("cls");
        cout << "\t\t--- MENU DO USUARIO ---\n\n"
             << "1 - Responder quiz de recomendacao\n"  
             << "2 - Assistir e Avaliar um Conteudo\n"      
             << "0 - Voltar.\n\n"
             << "\tResposta: ";
        cin >> op;

        switch (op) {
            case 1: break;
            case 2: {
                system("cls");
                string nomeBusca;
                double notaInput;
                cout << "Digite o nome exato do filme que deseja assistir: ";
                cin.ignore();
                getline(cin, nomeBusca);
                
                Nodo* atual = catalogo.getCabeca();
                bool encontrado = false;

                while (atual != nullptr) {
                    if (atual->dado.getNome() == nomeBusca) {
                        cout << "\nInserindo nota de avaliacao (1.0 a 5.0): ";
                        cin >> notaInput;
                        
                        atual->dado.incrementarVisualizacao();
                        atual->dado.avaliarConteudo(notaInput);
                        
                        cout << "\nSucesso! Filme assistido e avaliado.\n";
                        encontrado = true;
                        break;
                    }
                    atual = atual->proximo;
                }

                if (!encontrado) {
                    cout << "\nFilme nao encontrado no catalogo.\n";
                }
                system("pause");
                break;
            }
            case 0: break;
            default: cout << "\n\t\tOpcao invalida. Tente novamente.\n"; system("pause"); break;
        }
    } while (op != 0); 
}

void cadastrar_filme() {
    system("cls");
    cout << "\t\t--- CADASTRAR NOVO CONTEUDO ---\n\n";
    string nome;
    int opTipo, opGenero, ano;
    double notaInicial = 0.0;
    int totalAvaliacoesIniciais = 0;

    cin.ignore();
    cout << "Nome do conteudo: ";
    getline(cin, nome);

    cout << "\nSelecione o Tipo:\n0 - Filme\n1 - Serie\n2 - Documentario\n3 - Anime\n4 - Outros\nOpcao: ";
    cin >> opTipo;

    cout << "\nSelecione o Genero:\n0 - Acao\n1 - Comedia\n2 - Drama\n3 - Terror\n4 - Ficcao Cientifica\n5 - Outros\nOpcao: ";
    cin >> opGenero;

    cout << "\nAno de Lancamento: ";
    cin >> ano;

    cout << "\nDefina as estrelas iniciais deste conteudo (0.0 para nenhuma, ou de 1.0 a 5.0): ";
    cin >> notaInicial;

    if (notaInicial >= 1.0 && notaInicial <= 5.0) {
        totalAvaliacoesIniciais = 1;
    } else {
        notaInicial = 0.0;
    }

    Tipo tipoSelecionado = static_cast<Tipo>(opTipo);
    Genero generoSelecionado = static_cast<Genero>(opGenero);

    // Instancia o conteúdo passando os dados coletados (views inicia como 0)
    Conteudo novoConteudo(nome, tipoSelecionado, generoSelecionado, ano, 0, notaInicial, totalAvaliacoesIniciais);
    catalogo.inserirConteudo(novoConteudo);

    ofstream arquivo("catalogo.txt", ios::app);
    if (arquivo.is_open()) {
        arquivo << nome << ";" 
                << opTipo << ";" 
                << opGenero << ";" 
                << ano << ";" 
                << 0 << ";"                  // views
                << notaInicial << ";"        // somaEstrelas
                << totalAvaliacoesIniciais   // totalAvaliacoes
                << "\n";   
        arquivo.close();
    } else {
        cout << "\n[Aviso] O conteudo foi salvo na memoria, mas nao foi possivel gravar no arquivo 'catalogo.txt'.\n";
    }

    cout << "\nConteudo \"" << nome << "\" cadastrado com sucesso!\n";
    cout << "Nota Registrada: " << novoConteudo.getMediaEstrelas() << " Estrelas (" << novoConteudo.getTotalAvaliacoes() << " avaliacoes)\n\n";
    system("pause");
}

void carregar_dados_iniciais() {
    ifstream arquivo("catalogo.txt");
    if (!arquivo.is_open()) {
        ofstream novoArquivo("catalogo.txt");
        novoArquivo.close();
        return;
    }
    string nome;
    string strTipo, strGenero, strAno, strViews, strSomaEstrelas, strTotalAvaliacoes;
    while (getline(arquivo, nome, ';')) {
        getline(arquivo, strTipo, ';');
        getline(arquivo, strGenero, ';');
        getline(arquivo, strAno, ';');
        getline(arquivo, strViews, ';');
        getline(arquivo, strSomaEstrelas, ';');
        getline(arquivo, strTotalAvaliacoes);    

        Tipo tipo = static_cast<Tipo>(stoi(strTipo));
        Genero genero = static_cast<Genero>(stoi(strGenero));
        int ano = stoi(strAno);
        int views = stoi(strViews);
        double somaEstrelas = stod(strSomaEstrelas);
        int totalAvaliacoes = stoi(strTotalAvaliacoes);

        Conteudo antigoConteudo(nome, tipo, genero, ano, views, somaEstrelas, totalAvaliacoes);
        catalogo.inserirConteudo(antigoConteudo);
    }
    arquivo.close();
}