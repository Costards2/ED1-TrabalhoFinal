#include <iostream>
#include <fstream>
#include <string>
#include <cstring>

// Correção dos caminhos considerando a estrutura de pastas do seu projeto
#include "../includes/Arvore.hpp"
#include "../includes/Conteudo.hpp"
#include "../includes/ListaCatalogo.hpp"
#include "../includes/RankingEstrelas.hpp"
#include "../includes/RankingVisualizacoes.hpp"
#include "../includes/Estatisticas.hpp"

using namespace std;

// Protótipos das funções do menu
void menu_geral();
void menu_user();
void menu_adm();
bool validar_adm();
void cadastrar_filme();
void carregar_dados_iniciais(); // Protótipo da carga de arquivos

// Instâncias globais das estruturas do sistema
//Arvore quiz;
ListaCatalogo catalogo;
Estatisticas geradorEstatisticas; // Objeto global de estatísticas adicionado

int main(){
    // Carrega os filmes do arquivo txt assim que o programa abre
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
            case 1:
                menu_user();
                break;
                
            case 2:
                if (validar_adm()) {
                    menu_adm();
                }
                else {
                    cout << "Acesso negado\n";
                    system("pause");
                }
                break;
                
            case 0:
                cout << "Saindo...\n";
                break;
                
            default:
                cout << "\n\t\tOpcao invalida. Tente novamente.\n";
                system("pause"); 
                break;
        }
        
    } while (op != 0);
}

void menu_adm() {
    int op = -1;

    do {
        system("cls");
        cout << "\t\t--- MENU ADMINISTRADOR ---\n"
             << "1 - Cadastrar filmes;\n"
             << "2 - Ver Estatisticas do Sistema;\n" // Nova opção exigida
             << "0 - Voltar.\n\n"
             << "--Resposta: ";
        
        cin >> op;

        switch (op) {
            case 1:
                cadastrar_filme();
                break;
                
            case 2:
                // Chama o método fachada simplificado que orquestra todo o relatório
                geradorEstatisticas.gerarRelatorioGeral(catalogo);
                system("pause");
                break;
                
            case 0:
                break;

            default:
                cout << "\n\t\tOpcao invalida. Tente novamente.\n";
                system("pause");
                break;
        }
    } while (op != 0); 
}

bool validar_adm() {
    FILE* adm;
    char senha_adm[20];
    char senha[20];

    // Abre buscando na pasta raiz do projeto usando o caminho relativo correto
    adm = fopen("cadastro_adms.bin", "rb");

    if (adm == NULL) {
        adm = fopen("cadastro_adms.bin", "wb");
        if (adm == NULL) {
            cout << "Problema para criar arquivo";
            exit(1);
        }
        else {
            cout << "\t\t-- Registrando adm --\nSenha: ";
            cin >> senha;
            
            fwrite(&senha, sizeof(senha), 1, adm);
            cout << "\nAdm cadastrado, voltando ao menu geral.\n";
            fclose(adm);
            system("pause");
            return true;
        }
    }
    else {
        cout << "\t\t-- Verificando ADM --\nSenha: ";
        cin >> senha;
        
        fread(&senha_adm, sizeof(senha_adm), 1, adm);
        fclose(adm);
        
        if (strcmp(senha, senha_adm) == 0) {
            return true;
        }
        else {
            cout << "\nSenha incorreta.\n";
            return false;
        }
    }
}

void menu_user() {
    int op = -1;

    do {
        system("cls");
        cout << "\t\t--- MENU DO USUARIO ---\n\n"
             << "1 - Responder quiz de recomendacao\n"  
             << "2 - Ver os melhores conteúdos\n"      
             << "0 - Voltar.\n\n"
             << "\tResposta: ";
        cin >> op;

        switch (op) {
            case 1:
                //quiz.percorrer();
                break;
                
            case 2:
                // Aqui entrará a lógica dos carrosséis das vitrines virtuais
                system("pause");
                break;
                
            case 0:
                break;

            default:
                cout << "\n\t\tOpcao invalida. Tente novamente.\n";
                system("pause");
                break;
        }
    } while (op != 0); 
}

void cadastrar_filme() {
    system("cls");
    cout << "\t\t--- CADASTRAR NOVO CONTEUDO ---\n\n";

    string nome;
    int opTipo, opGenero, ano;

    cin.ignore();
    cout << "Nome do conteudo: ";
    getline(cin, nome);

    cout << "\nSelecione o Tipo:\n"
         << "0 - Filme\n"
         << "1 - Serie\n"
         << "2 - Documentario\n"
         << "3 - Anime\n"
         << "4 - Outros\n"
         << "Opcao: ";
    cin >> opTipo;

    cout << "\nSelecione o Genero:\n"
         << "0 - Acao\n"
         << "1 - Comedia\n"
         << "2 - Drama\n"
         << "3 - Terror\n"
         << "4 - Ficcao Cientifica\n"
         << "5 - Outros\n"
         << "Opcao: ";
    cin >> opGenero;

    cout << "\nAno de Lancamento: ";
    cin >> ano;

    Tipo tipoSelecionado = static_cast<Tipo>(opTipo);
    Genero generoSelecionado = static_cast<Genero>(opGenero);

    Conteudo novoConteudo(nome, tipoSelecionado, generoSelecionado, ano);
    catalogo.inserirConteudo(novoConteudo);

    cout << "\nConteudo \"" << nome << "\" cadastrado com sucesso no catalogo!\n\n";
    system("pause");
}

// Escopo base pronto para receber o algoritmo de leitura do txt
void carregar_dados_iniciais() {
    // A lógica de leitura de arquivos (ifstream) que processará o 'catalogo.txt' entrará aqui
}