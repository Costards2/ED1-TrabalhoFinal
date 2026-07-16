#include "../includes/Conteudo.hpp"
#include <iostream>

using namespace std;

/**
 * Construtor vazio
 */
Conteudo::Conteudo() {
    nome = "";
    tipo = Tipo::OUTROS;
    genero = Genero::OUTROS;
    anoLancamento = 0;
    numVisualizacoes = 0;
    somaEstrelas = 0.0;
    totalAvaliacoes = 0;
}

/**
 * Construtor
 */
Conteudo::Conteudo(string nome, Tipo tipo, Genero genero, int anoLancamento) {
    this->nome = nome;
    this->tipo = tipo;
    this->genero = genero;
    this->anoLancamento = anoLancamento;
    this->numVisualizacoes = 0;
    this->somaEstrelas = 0.0;
    this->totalAvaliacoes = 0;
}

/**
 * Construtor usado para persistencia de arquivos
 */
Conteudo::Conteudo(string nome, Tipo tipo, Genero genero, int anoLancamento, int numVisualizacoes, double somaEstrelas, int totalAvaliacoes) {
    this->nome = nome;
    this->tipo = tipo;
    this->genero = genero;
    this->anoLancamento = anoLancamento;
    this->numVisualizacoes = numVisualizacoes;
    this->somaEstrelas = somaEstrelas;
    this->totalAvaliacoes = totalAvaliacoes;
}

// ---- MÉTODOS DE ACESSO (GETTERS E SETTERS) DO ATRIBUTO 'NOME' ----

string Conteudo::getNome() const {
    return nome;
}

void Conteudo::setNome(const string& novoNome) {
    nome = novoNome;
}

// ---- MÉTODOS DE ACESSO E CONVERSÃO DO ATRIBUTO 'TIPO' ----

Tipo Conteudo::getTipo() const {
    return tipo;
}

/**
 * Traduz a constante abstrata do Enum (Tipo) para uma string em formato de texto legível.
 */
string Conteudo::getTipoString() const {
    switch (tipo) {
        case Tipo::FILME:        return "Filme";
        case Tipo::SERIE:        return "Serie";
        case Tipo::DOCUMENTARIO: return "Documentario";
        case Tipo::ANIME:        return "Anime";
        default:                 return "Outros";
    }
}

void Conteudo::setTipo(Tipo novoTipo) {
    tipo = novoTipo;
}

// ---- MÉTODOS DE ACESSO E CONVERSÃO DO ATRIBUTO 'GÊNERO' ----

Genero Conteudo::getGenero() const {
    return genero;
}

/**
 * Traduz a constante abstrata do Enum (Gênero) para uma string.
 */
string Conteudo::getGeneroString() const {
    switch (genero) {
        case Genero::ACAO:              return "Acao";
        case Genero::COMEDIA:           return "Comedia";
        case Genero::DRAMA:             return "Drama";
        case Genero::TERROR:            return "Terror";
        case Genero::FICCAO_CIENTIFICA: return "Ficcao Cientifica";
        default:                        return "Outros";
    }
}

void Conteudo::setGenero(Genero novoGenero) {
    genero = novoGenero;
}

// ---- MÉTODOS DE ACESSO DO ATRIBUTO 'ANOLANCAMENTO' ----

int Conteudo::getAnoLancamento() const {
    return anoLancamento;
}

void Conteudo::setAnoLancamento(int ano) {
    anoLancamento = ano;
}

// ---- MÉTODOS DE CONTROLE DO ENGAJAMENTO (VISUALIZAÇÕES) ----

int Conteudo::getNumVisualizacoes() const {
    return numVisualizacoes;
}

void Conteudo::setNumVisualizacoes(int views) {
    numVisualizacoes = views;
}

/**
 * Incrementa o contador de acessos do conteúdo em 1 unidade toda vez que ele é assistido.
 */
void Conteudo::incrementarVisualizacao() {
    numVisualizacoes++;
}

// ---- MÉTODOS DE CONTROLE DA MÉTRICA DE QUALIDADE (ESTRELAS) ----

/**
 * Registra o voto de um usuário.
 * Realiza uma validação robusta para garantir que a nota informada está estritamente entre 1.0 e 5.0.
 */
void Conteudo::avaliarConteudo() {
    double estrelas;
    cout << "Avalie com um numero de 1 a 5!" <<endl;
    do{
        cout << "Estrelas: ";
        cin >> estrelas;
        if (estrelas >= 1.0 && estrelas <= 5.0) {
            somaEstrelas += estrelas; // Acumula o valor absoluto da nota dada
            totalAvaliacoes++;        // Registra que mais um voto válido foi computado
            cout << totalAvaliacoes << endl << somaEstrelas;
            system("pause");
            break;
        }
        else{
            cout << "Digite um numero valido";
            system("pause");
        }
    }while(1);
}

/**
 * Calcula dinamicamente a média matemática das notas.
 */
double Conteudo::getMediaEstrelas() const {
    if (totalAvaliacoes == 0) return 0.0;
    return somaEstrelas / totalAvaliacoes;
}

int Conteudo::getTotalAvaliacoes() const {
    return totalAvaliacoes;
}

double Conteudo::getSomaEstrelas() const {
    return somaEstrelas;
}
