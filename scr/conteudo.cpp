#include "../includes/Conteudo.hpp"
#include <iostream>

using namespace std;

// Construtor padrao inicializando tudo zerado/vazio
Conteudo::Conteudo() {
    nome = "";
    tipo = Tipo::OUTROS;
    genero = Genero::OUTROS;
    anoLancamento = 0;
    numVisualizacoes = 0;
    somaEstrelas = 0.0;
    totalAvaliacoes = 0;
}

// Construtor completo para quando cadastramos um novo item do menu
Conteudo::Conteudo(string nome, Tipo tipo, Genero genero, int anoLancamento) {
    this->nome = nome;
    this->tipo = tipo;
    this->genero = genero;
    this->anoLancamento = anoLancamento;
    this->numVisualizacoes = 0;
    this->somaEstrelas = 0.0;
    this->totalAvaliacoes = 0;
}

// Novo construtor completo para carregar os dados persistidos do catalogo.txt
Conteudo::Conteudo(string nome, Tipo tipo, Genero genero, int anoLancamento, int numVisualizacoes, double somaEstrelas, int totalAvaliacoes) {
    this->nome = nome;
    this->tipo = tipo;
    this->genero = genero;
    this->anoLancamento = anoLancamento;
    this->numVisualizacoes = numVisualizacoes;
    this->somaEstrelas = somaEstrelas;
    this->totalAvaliacoes = totalAvaliacoes;
}

string Conteudo::getNome() const {
    return nome;
}

void Conteudo::setNome(const string& novoNome) {
    nome = novoNome;
}

Tipo Conteudo::getTipo() const {
    return tipo;
}

// Traduz o enum para texto puro na interface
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

Genero Conteudo::getGenero() const {
    return genero;
}

// Traduz o enum para texto puro na interface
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

int Conteudo::getAnoLancamento() const {
    return anoLancamento;
}

void Conteudo::setAnoLancamento(int ano) {
    anoLancamento = ano;
}

int Conteudo::getNumVisualizacoes() const {
    return numVisualizacoes;
}

void Conteudo::setNumVisualizacoes(int views) {
    numVisualizacoes = views;
}

void Conteudo::incrementarVisualizacao() {
    numVisualizacoes++;
}

// Computa a nota em estrelas
void Conteudo::avaliarConteudo(double estrelas) {
    if (estrelas >= 1.0 && estrelas <= 5.0) {
        somaEstrelas += estrelas;
        totalAvaliacoes++;
    }
}

// Calcula a media das estrelas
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