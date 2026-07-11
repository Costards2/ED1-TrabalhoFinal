#include <iostream>
#include <fstream>
#include "Arvore.h"
#include "conteudo.hpp"

using namespace std;

Arvore quiz;

int main(){

    menu_geral();

    return 0;
}

#include <iostream>

using namespace std;

void menu_geral() {
    int op = -1, val; 

    do {
        system("cls");
        cout << "\t\t--- MENU ---\n"
             << "1 - Menu usuário;\n"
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
                cout << "\n\t\tOpção inválida. Tente novamente.\n";
                system("pause"); 
                break;
        }
        
    } while (op != 0);
}

void menu_adm() {
    int op = -1;

    do {
        system("cls");
        cout << "\t\t--- MENU ---\n"
             << "1 - Cadastrar filmes;\n"
             << "0 - Voltar.\n\n"
             << "--Resposta: ";
        
        cin >> op;

        switch (op) {
            case 1:
                cadastrar_filme();
                break;
                
            default:
                cout << "\n\t\tOpção inválida. Tente novamente.\n";
                break;
        }
    } while (op != 0); 
}

bool validar_adm() {
    FILE* adm;
    char senha_adm[20];
    char senha[20];

    //tenta abrir arq para leitura
    adm = fopen("cadastro_adms.bin", "rb");

    // se o arq não existe, criamos
    if (adm == NULL) {
        adm = fopen("cadastro_adms.bin", "wb");
        if (adm == NULL) {
            cout << "Problema para criar arquivo";
            exit(1);
        }
        else {

            // lemos senha no teclado e salvamos no arq
            cout << "\t\t-- Registrando adm --\nSenha: ";
            cin >> senha;
            
            fwrite(&senha, sizeof(senha), 1, adm);
            cout << "\nAdm cadastrado, voltando ao menu geral.\n";
            fclose(adm);
            
            return true; //libera o acesso
        }
    }
    else {

        //se o arq existe
        cout << "\t\t-- Verificando ADM --\nSenha: ";
        
        //lemos a senha digitada e comparamos com oq tem no arq
        cin >> senha;
        
        fread(&senha_adm, sizeof(senha_adm), 1, adm);
        fclose(adm);
        
        if (strcmp(senha, senha_adm) == 0) {
            return true; // Acesso liberado
        }
        else {
            cout << "\nSenha incorreta.\n";
            return false; // Acesso negado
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
                quiz.percorrer();
                break;
                
            case 2:
                // colocar função que calcula os melhores
                break;
                
            default:
                cout << "\n\t\tOpção inválida. Tente novamente.\n";
                break;
        }
    } while (op != 0); 
}