#include "Conteudo.hpp"
#include <iostream>

using namespace std;

Conteudo::Conteudo() {
    nome = "";
    tipo = Tipo::OUTROS;
    genero = Genero::OUTROS;
    anoLancamento = 0;
    numVisualizacoes = 0;
}

Conteudo::Conteudo(string nome, Tipo tipo, Genero genero, int anoLancamento) {
    this->nome = nome;
    this->tipo = tipo;
    this->genero = genero;
    this->anoLancamento = anoLancamento;
    this->numVisualizacoes = 0;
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