#include <cctype>

#include "../include/dominios.hpp"

using namespace std;

bool isespecial(char caractere){
    if(caractere == '!' || caractere ==  '"' || caractere ==  '#' ||  caractere == '$' ||  caractere ==   '%' ||  caractere ==  '&' ||  caractere ==  '?'){
    return true;
    } else return false;
}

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

/***************************** NOME *********************************************************/

void Nome::validar(string valor){
    int tamanho = valor.length();
    if(tamanho < 5){
        throw invalid_argument("O nome precisa ter mais de 5 caracteres.");
    } else if(tamanho > 20){
        throw invalid_argument("O nome precisa ter menos de 20 caracteres.");
    }

    //Valida se a primeira letra é maiúscula
    if(!isupper(valor.at(0))){
        throw invalid_argument("A primeira letra deve ser maiúscula.");
    }

    //Valida se último caractere é uma letra
    if(!isalpha(valor.at(tamanho-1))){
        throw invalid_argument("O último caractere precisa ser uma letra.");
    }

    char letra_anterior = valor.at(0);

    //Valida se cada caractere é letra/espaço
    for(int i = 1; i < tamanho; i++){
        if(!isalpha(valor.at(i)) && valor.at(i) != ' '){
            throw invalid_argument("O nome deve ser composto por letras e espaços");
        }

        //Valida se não ha dois espaços consecutivos
        if(letra_anterior == ' '){
            if(valor.at(i) == ' ' || !isupper(valor.at(i)) ){
                throw invalid_argument("Após um espaço o proximo caractere deve ser uma letra maiúscula.");
            }
        }

        letra_anterior = valor.at(i);
    }
}

void Nome::setValor(string valor){
    validar(valor);
    this->valor = valor;
}

string Nome::getValor() const{
    return valor;
}


/**************************************** SENHA *********************************************/

void Senha::validar(string valor){
    if(valor.length() != 5){
        throw invalid_argument("A senha deve conter 5 caracteres.");
    }
    

    int count_upper = 0, count_lower = 0, count_digitos = 0, count_especial = 0;

    char primeiro_caractere = valor.at(0);
        if(islower(primeiro_caractere)){
            count_lower++;
        } else if(isupper(primeiro_caractere)){
            count_upper++;
        } else if(isdigit(primeiro_caractere)){
            count_digitos++;
        } else if(isespecial(primeiro_caractere)){
            count_especial++;
        }
    
    for(int i = 1; i < valor.length(); i++){
        char caractere = valor.at(i);
       if(isdigit(caractere)){
            if(isdigit(valor.at(i-1))){
                throw invalid_argument("Não digite dois numeros consecutivos.");
            }
        }  else if(isalpha(caractere)){
            if(isupper(caractere)){ count_upper++;
            } else count_lower++; 
            if(isalpha(valor.at(i-1))){
                throw invalid_argument("Não digite duas letras consecutivas.");
            }
        } else if(isespecial(caractere)) count_especial++;
        
    }
    if(count_digitos < 1 || count_especial < 1 || count_lower < 1 || count_upper < 1){
        throw invalid_argument("A senha precisa conter pelo menos um número, uma letra minúscula, uma letra maiúscula e um caractere especial.");
   }
}

void Senha::setValor(string valor){
    validar(valor);
    this->valor = valor;
}

string Senha::getValor() const{
    return valor;
}