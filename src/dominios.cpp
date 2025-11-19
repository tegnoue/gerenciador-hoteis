#include <cctype>

#include "../include/dominios.hpp"

using namespace std;

/*********************************** CAPACIDADE ***********************************************/

void Capacidade::validar(int valor){
    if(valor < 1 || valor > 4){
        throw invalid_argument("Capacidade invalida! O valor precisa estar entre 1 e 4");
    }
};

void Capacidade::setValor(int valor){
    validar(valor);
    this->valor = valor;
};

int Capacidade::getValor() const{
    return valor;
}


/***************************** CODIGO *********************************************************/

void Codigo::validar(string valor){
    if(valor.length() != 10){
        throw invalid_argument("O código deveria ter 10 caracteres.");
    }

    for(int i = 0; i < 10; i++){
        char caractere = valor.at(i);
        if(!isdigit(caractere) && !isalpha(caractere)){
            throw invalid_argument("Todos os caracteres precisam ser numericos ou letras.");
        }   
    }
}

void Codigo::setValor(string valor){
    validar(valor);
    this->valor = valor;
}

string Codigo::getValor() const{
    return valor;
}

/************************************** NUMERO ***********************************************/

void Numero::validar(int valor){
    if(valor < 1 || valor > 999){
        throw invalid_argument("O numero precisa estar entre 1 e 999.");
    }
}

void Numero::setValor(int valor){
    validar(valor);
    this->valor = valor;
}

int Numero::getValor() const{
    return valor;
}

/************************************** RAMAL ***********************************************/

void Ramal::validar(int valor){
    if(valor < 0 || valor > 50){
        throw invalid_argument("O numero precisa estar entre 0 e 50.");
    }
}

void Ramal::setValor(int valor){
    validar(valor);
    this->valor = valor;
}

int Ramal::getValor() const{
    return valor;
}


/**************************************** TELEFONE *********************************************/

void Telefone::validar(string valor){
    if(valor.at(0) != '+'){
        throw invalid_argument("O telefone deve seguir o modelo: +DDDDDDDDDDDDDD");
    }
    for(int i = 1; i < 14; i++){
        if(!isdigit(valor.at(i))){
            throw invalid_argument("O numero de telefone deve ser composto do simbolo '+' seguido por apenas numeros sem espaços e traço");
        }
    }
}

void Telefone::setValor(string valor){
    validar(valor);
    this->valor = valor;
}

string Telefone::getValor() const{
    return valor;
}




