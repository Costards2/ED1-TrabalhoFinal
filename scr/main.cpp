#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <iomanip> // Para formatar a média com casas decimais

#include "../includes/Arvore.hpp"
#include "../includes/Conteudo.hpp"
#include "../includes/Lista.hpp"
#include "../includes/RankingEstrelas.hpp"
#include "../includes/RankingVisualizacoes.hpp"
#include "../includes/Estatisticas.hpp"

using namespace std;

// Protótipos das Funções
void menu_geral();
void menu_user();
void menu_adm();
bool validar_adm();
void cadastrar_filme();
void carregar_dados_iniciais();
void salvar_dados_catalogo();
void assistirAvaliar();
void ver_filmes();
int contarElementos(Lista &l);

// Instâncias Globais do Sistema
Arvore quiz;
Lista catalogo;
Estatisticas geradorEstatisticas;

int main(){
    carregar_dados_iniciais();
    menu_geral();
    return 0;
}

/**
 * Menu Principal (Geral).
 */
void menu_geral() {
    int op = -1;
    do {
        system("cls"); // Limpa a tela do console para fins estéticos (Windows)
        cout << "\t\t--- MENU ---\n"
             << "1 - Menu usuario;\n"
             << "2 - Menu adm;\n"
             << "0 - Sair.\n\n"
             << "--Resposta: ";
        cin >> op;
        switch (op) {
            case 1: menu_user(); break;
            case 2:
                // Só concede acesso ao menu do ADM caso a validação do arquivo binário retorne verdadeiro
                if (validar_adm()) menu_adm();
                else { cout << "Acesso negado\n"; system("pause"); }
                break;
            case 0: cout << "Saindo...\n"; break;
            default: cout << "\n\t\tOpcao invalida. Tente novamente.\n"; system("pause"); break;
        }
    } while (op != 0);
}

/**
 * Menu Administrativo.
 */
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
            // Invoca a classe especialista Estatisticas passando a lista atual por referência
            case 2: geradorEstatisticas.gerarRelatorioGeral(catalogo); system("pause"); break;
            case 0: break;
            default: cout << "\n\t\tOpcao invalida. Tente novamente.\n"; system("pause"); break;
        }
    } while (op != 0);
}

/**
 * Sistema de Autenticação Baseado em Arquivos Binários.
 */
bool validar_adm() {
    FILE* adm;
    char senha_adm[20];
    char senha[20];

    // Tenta abrir o arquivo binário em modo de leitura
    adm = fopen("data/cadastro_adms.bin", "rb");
    if (adm == NULL) {
        // Se o arquivo não existir, abre em modo de escrita para registrar a primeira senha mestre
        adm = fopen("data/cadastro_adms.bin", "wb");
        if (adm == NULL) { cout << "Problema para criar arquivo"; exit(1); }
        else {
            cout << "\t\t-- Registrando adm --\nSenha: "; cin >> senha;
            fwrite(&senha, sizeof(senha), 1, adm); // Gravação em bloco binário puro
            cout << "\nAdm cadastrado, voltando ao menu geral.\n";
            fclose(adm); system("pause"); return true;
        }
    } else {
        // Se o arquivo já existir, lê a senha salva em memoria e compara com o input do console
        cout << "\t\t-- Verificando ADM --\nSenha: "; cin >> senha;
        fread(&senha_adm, sizeof(senha_adm), 1, adm);
        fclose(adm);

        // strcmp retorna 0 se as cadeias de caracteres forem idênticas
        if (strcmp(senha, senha_adm) == 0) return true;
        else { cout << "\nSenha incorreta.\n"; return false; }
    }
}

/**
 * Menu do Usuário Comum.
 */
void menu_user() {
    int op = -1;

    do {
        system("cls");
        cout << "\t\t--- MENU DO USUARIO ---\n\n"
             << "1 - Responder quiz de recomendacao\n"
             << "2 - Assistir e Avaliar um Conteudo\n"
             << "3 - Ver todos os filmes\n"
             << "4 - Ver Ranking de Visualizacoes (Mais vistos)\n"
             << "5 - Ver Ranking de Estrelas (Mais avaliados)\n"
             << "0 - Voltar.\n\n"
             << "\tResposta: ";
        cin >> op;

        switch (op) {
            case 1: {
                // Instanciamos uma lista limpa para cada execução do quiz, evitando acúmulo de duplicatas
                ListaDupla recomendacoes;
                quiz.percorrer(catalogo, recomendacoes);
                recomendacoes.visualizar();
                break;
            }
            case 2:
                assistirAvaliar();
                break;
            case 3:
                ver_filmes();
                break; 
            case 4: {
                system("cls");
                RankingVisualizacoes rVisualizacoes;
                
                // Popula o ranking a partir do catálogo original
                Nodo* atual = catalogo.getCabeca();
                while (atual != nullptr) {
                    rVisualizacoes.inserir(atual->dado);
                    atual = atual->proximo;
                }

                // Inicia o carrossel interativo de navegação do ranking
                nodo2* navegador = nullptr;
                char opRank = ' ';
                do {
                    system("cls");
                    rVisualizacoes.imprimirCarrossel(navegador, opRank);
                    cin >> opRank;
                } while (opRank != 'M' && opRank != 'm');
                break;
            }
            case 5: {
                system("cls");
                RankingEstrelas rEstrelas;

                // Popula o ranking a partir do catálogo original
                Nodo* atual = catalogo.getCabeca();
                while (atual != nullptr) {
                    rEstrelas.inserir(atual->dado);
                    atual = atual->proximo;
                }

                // Inicia o carrossel interativo de navegação do ranking
                nodo2* navegador = nullptr;
                char opRank = ' ';
                do {
                    system("cls");
                    rEstrelas.imprimirCarrossel(navegador, opRank);
                    cin >> opRank;
                } while (opRank != 'M' && opRank != 'm');
                break;
            }
            case 0:
                break;
            default:
                cout << "\n\t\tOpcao invalida. Tente novamente.\n"; system("pause"); break;
        }
    } while (op != 0);
}

/**
 * Fluxo de Criação e Cadastro de Novos Filmes/Séries.
 */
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

    // Regra de Negócio: Se receber nota inicial válida, o sistema computa o primeiro voto para o histórico
    if (notaInicial >= 1.0 && notaInicial <= 5.0) {
        totalAvaliacoesIniciais = 1;
    } else {
        notaInicial = 0.0; // Tratamento de segurança caso o usuário digite um valor fora do escopo
    }

    // Conversão segura do tipo inteiro (do menu) para o tipo enumerado (Enum Class)
    Tipo tipoSelecionado = static_cast<Tipo>(opTipo);
    Genero generoSelecionado = static_cast<Genero>(opGenero);

    // Registra a soma das notas (notaInicial * totalAvaliacoesIniciais) para o construtor do Conteudo
    Conteudo novoConteudo(nome, tipoSelecionado, generoSelecionado, ano, 0, (notaInicial * totalAvaliacoesIniciais), totalAvaliacoesIniciais);
    catalogo.inserirConteudo(novoConteudo);

    // Salva o catálogo inteiro atualizado de volta para o arquivo txt
    salvar_dados_catalogo();

    cout << "\nConteudo \"" << nome << "\" cadastrado com sucesso!\n";
    cout << "Nota Registrada: " << novoConteudo.getMediaEstrelas() << " Estrelas (" << novoConteudo.getTotalAvaliacoes() << " avaliacoes)\n\n";
    system("pause");
}

/**
 * Lê o arquivo em formato CSV delimitado por ponto e vírgula (;)
 */
void carregar_dados_iniciais() {
    ifstream arquivo("data/catalogo.txt");

    // Se o arquivo não existir, cria um em branco para evitar erros futuros de execução
    if (!arquivo.is_open()) {
        ofstream novoArquivo("data/catalogo.txt");
        novoArquivo.close();
        return;
    }

    string linha;

    // Começa lendo a linha inteira
    while (getline(arquivo, linha)) {

        // Limpeza rápida para ignorar linhas vazias no arquivo txt
        while (!linha.empty() && (linha.back() == '\r' || linha.back() == '\n')) {
            linha.pop_back();
        }
        if (linha.empty()) {
            continue;
        }

        // Nós colocamos a linha limpa dentro do "dado" para podermos fatiar ela
        stringstream dado(linha);

        string nome;
        string strTipo, strGenero, strAno, strViews, strSomaEstrelas, strTotalAvaliacoes;

        // Agora usamos "dado" pra separar e atribuir cada atributo
        getline(dado, nome, ';');
        getline(dado, strTipo, ';');
        getline(dado, strGenero, ';');
        getline(dado, strAno, ';');
        getline(dado, strViews, ';');
        getline(dado, strSomaEstrelas, ';');
        getline(dado, strTotalAvaliacoes); // Lê o resto da linha até o final

        // Se o nome começar com quebra de linha ou espaços invisíveis, limpa
        while (!nome.empty() && (nome.front() == '\n' || nome.front() == '\r' || nome.front() == ' ' || (unsigned char)nome.front() > 127)) {
            nome.erase(0, 1);
        }
        // Se as strings vierem vazias por algum erro de leitura, pula a linha
        if (strTipo.empty() || strGenero.empty() || strAno.empty() || strViews.empty()) {
            continue;
        }

        // Converte as variáveis que vieram como strings brutas de volta para os seus tipos de dados nativos
        Tipo tipo = static_cast<Tipo>(stoi(strTipo));
        Genero genero = static_cast<Genero>(stoi(strGenero));
        int ano = stoi(strAno);
        int views = stoi(strViews);
        double somaEstrelas = stod(strSomaEstrelas);
        int totalAvaliacoes = stoi(strTotalAvaliacoes);

        // Instancia o objeto carregado de dados históricos e reconstrói o nó dentro do catálogo
        Conteudo antigoConteudo(nome, tipo, genero, ano, views, somaEstrelas, totalAvaliacoes);
        catalogo.inserirConteudo(antigoConteudo);
    }
    arquivo.close();
}

/**
 * Sobrescreve o arquivo "catalogo.txt" com o estado atual da lista em memória RAM.
 * Utiliza as propriedades e métodos oficiais do seu Conteudo.cpp.
 */
void salvar_dados_catalogo() {
    ofstream arquivo("data/catalogo.txt", ios::out | ios::trunc);

    if (arquivo.is_open()) {
        Nodo* atual = catalogo.getCabeca();
        while (atual != nullptr) {
            // Utilizando getSomaEstrelas() e getAnoLancamento() oficiais da sua classe Conteudo
            arquivo << atual->dado.getNome() << ";"
                    << static_cast<int>(atual->dado.getTipo()) << ";"
                    << static_cast<int>(atual->dado.getGenero()) << ";"
                    << atual->dado.getAnoLancamento() << ";"
                    << atual->dado.getNumVisualizacoes() << ";"
                    << atual->dado.getSomaEstrelas() << ";"
                    << atual->dado.getTotalAvaliacoes() << "\n";

            atual = atual->proximo;
        }
        arquivo.close();
    } else {
        cout << "\n[Erro] Nao foi possivel gravar as atualizacoes no arquivo de catalogo.\n";
    }
}

/**
 * Encontra, incrementa visualizações e avalia um título.
 */
void assistirAvaliar(){
    string nomeBusca;

    system("cls");
    cout << "Digite o nome exato do filme que deseja assistir: ";
    cin.ignore(); // Limpa o buffer de entrada do caractere '\n' deixado pelo cin anterior
    getline(cin, nomeBusca); // Captura nomes compostos com espaços de forma correta

    // Algoritmo de Busca Sequencial nativo sobre a estrutura de lista encadeada simples
    Nodo* atual = catalogo.getCabeca();
    bool encontrado = false;

    while (atual != nullptr) {
        if (atual->dado.getNome() == nomeBusca) {
            // Incrementa o número de visualizações do nó na memória RAM
            atual->dado.incrementarVisualizacao();

            // Chama o fluxo de inserção de notas em loop robusto do seu Conteudo.cpp
            atual->dado.avaliarConteudo();

            // Sincroniza as alterações de visualização e votos gravando-as no arquivo persistente
            salvar_dados_catalogo();

            cout << "\nSucesso! Filme assistido e avaliado.\n";
            encontrado = true;
            break;
        }

        atual = atual->proximo;
    }
    if (!encontrado)
        cout << "\nFilme nao encontrado no catalogo.\n";

    system("pause");
}

// Função auxiliar para contar quantos elementos existem no catálogo
int contarElementos(Lista &l) {
    int cont = 0;
    Nodo* atual = l.getCabeca();
    while (atual != nullptr) {
        cont++;
        atual = atual->proximo;
    }
    return cont;
}

/**
 * Exibe todos os filmes em páginas interativas.
 */
void ver_filmes() {
    int qtd = contarElementos(catalogo);

    if (qtd == 0) {
        cout << "\nNenhum filme cadastrado.\n" << endl;
        system("pause");
        return;
    }

    int por_pagina = 5;
    int pagina = 0;
    char op; 

    while (true) {
        system("cls"); // Limpa a tela para a paginação ficar bonita

        int inicio = pagina * por_pagina;

        cout << "\n--- Filmes (Pagina " << pagina + 1 << ") ---\n" << endl;

        // Avança o ponteiro até o primeiro filme da página atual
        Nodo* atual = catalogo.getCabeca();
        for (int i = 0; i < inicio && atual != nullptr; i++) {
            atual = atual->proximo;
        }

        // Exibe até 5 mídias a partir do ponto que paramos
        int exibidos = 0;
        Nodo* aux = atual;
        while (aux != nullptr && exibidos < por_pagina) {
            Conteudo midia = aux->dado;

            // Calcula a média das estrelas de forma segura
            double media = 0.0;
            if (midia.getTotalAvaliacoes() > 0) {
                media = midia.getSomaEstrelas() / midia.getTotalAvaliacoes();
            }

            // Mostra o índice global do filme (inicio + exibidos + 1)
            cout << (inicio + exibidos + 1) << " - " << midia.getNome();
            cout << fixed << setprecision(2) << "   Media: " << media << "\n" << endl;

            aux = aux->proximo;
            exibidos++;
        }

        // Menu de navegação intuitivo
        cout << "\n[<] Anterior   [>] Proxima   [0] Voltar\n";
        cout << "Opcao: ";
        cin >> op;

        switch (op) {
            case '<':
                if (pagina > 0) {
                    pagina--;
                }
                break;

            case '>':
                // Verifica se existe uma próxima página
                if ((pagina + 1) * por_pagina < qtd) {
                    pagina++;
                }
                break;

            case '0':
                return;

            default:
                cout << "\nOpcao invalida. Use '<', '>' ou '0'." << endl;
                system("pause");
                break;
        }
    }
}