#include "../includes/NodoDuplo.hpp"

// Construtor inicializando os ponteiros vizinhos como nulos
NodoDuplo::NodoDuplo(Conteudo c) {
    dado = c;
    anterior = nullptr;
    proximo = nullptr;
}