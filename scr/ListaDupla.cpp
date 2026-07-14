#include "../includes/ListaDupla.hpp"

// Construtor inicializando os ponteiros vizinhos como nulos
ListaDupla::ListaDupla(Conteudo c) {
    dado = c;
    ant = nullptr;
    proximo = nullptr;
}