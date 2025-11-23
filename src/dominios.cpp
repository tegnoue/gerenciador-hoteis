#include <cctype>

#include "../include/dominios.hpp"
#include "../include/entidades.hpp"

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


/**************************************** EMAIL *********************************************/

void Email::validar(string valor){
    //Valida tamahnho da string
    if(valor.length() > (255+65)){
        throw invalid_argument("o email é muito longo.");
    }

    //Separa parte local do domínio
    int posicao_arroba = valor.find('@');

    if(posicao_arroba <= 0){
        throw invalid_argument("Insira um email válido : parte-local@dominio");
    }

    string parte_local = valor.substr(0, posicao_arroba);
    string dominio =  valor.substr((posicao_arroba + 1));


    //Valida parte local
    if(parte_local.length() > 64){
        throw invalid_argument("A parte local do email deve ter no máximo 64 caracteres.");
    }

    char primeira_letra_parte_local = parte_local.at(0);
    if(!islower(primeira_letra_parte_local) && !isdigit(primeira_letra_parte_local)){
        throw invalid_argument("Insira um endereço de email invalido, o primeiro caractere deve ser letra minuscula ou digito.");
    }

    char ultima_letra_parte_local = parte_local.at(parte_local.length()-1);

    if(!islower(ultima_letra_parte_local) && !isdigit(ultima_letra_parte_local)){
        throw invalid_argument("Insira um endereço de email invalido, o ultimo caractere deve ser letra minuscula ou digito.");
    }

    for(int i = 1; i < parte_local.length(); i++){
        if(!islower(parte_local.at(i)) && (parte_local.at(i) !=  '-') && (parte_local.at(i) != '.') && !isdigit(parte_local.at(i))){
            throw invalid_argument("O email deve ser composto apenas por letras minusculas, dígitos, hifens e pontos");            
        } else if((parte_local.at(i) ==  '-')){
            if(primeira_letra_parte_local == '-' || primeira_letra_parte_local == '.') throw invalid_argument("O email não pode conter dois hífens/pontos consecutivos .");
        } else if((parte_local.at(i) == '.')){
            if(primeira_letra_parte_local == '.' || primeira_letra_parte_local == '-') throw invalid_argument("O email não pode conter dois hifens/pontos consecutivos");
        }
        primeira_letra_parte_local = parte_local.at(i);
    }

    //Valida dominio
    if(dominio.length() > 255){
        throw invalid_argument("O dominio do email deve ter no máximo 255 caracteres.");
    }

    char primeira_letra_dominio = dominio.at(0);
    if(!islower(primeira_letra_dominio) && !isdigit(primeira_letra_dominio)){
        throw invalid_argument("Insira um endereço de email invalido, o primeiro caractere deve ser letra minuscula ou digito.");
    }

    char ultima_letra_dominio = dominio.at(dominio.length()-1);
    if(!islower(ultima_letra_dominio) && !isdigit(ultima_letra_dominio)){
        throw invalid_argument("Insira um endereço de email invalido, o ultimo caractere deve ser letra minuscula ou digito.");
    }

    int count_partes = 0;

    for(int i = 1; i < dominio.length(); i++){
        if(!islower(dominio.at(i)) && (dominio.at(i) !=  '-') && (dominio.at(i) != '.') && !isdigit(dominio.at(i))){
            throw invalid_argument("O email deve ser composto apenas por letras minusculas, dígitos, hifens e pontos");            
        } else if((dominio.at(i) ==  '-')){
            if(primeira_letra_dominio == '-' || primeira_letra_dominio == '.') throw invalid_argument("O email não pode conter dois pontos/hífens consecutivos.");
        } else if((dominio.at(i) == '.')){
            count_partes++;
            if(primeira_letra_dominio == '.' || primeira_letra_dominio == '-') throw invalid_argument("O email não pode conter dois pontos/hifens consecutivos");
        }
        primeira_letra_dominio = dominio.at(i);
    }
}

void Email::setValor(string valor){
    validar(valor);
    this->valor = valor;
}

string Email::getValor() const{
    return valor;
}

/*******************************************  ENDERECO  ***********************************************************/

void Endereco::validar(string valor){
    // Valida tamanho (5 a 30 caracteres)
    if(valor.length() < 5 || valor.length() > 30){
        throw invalid_argument("O endereco deve ter entre 5 e 30 caracteres.");
    }

    // Valida restrições de início e fim
    // Regra: primeiro e último caracter não pode ser virgula, ponto ou espaço em branco
    char primeiro = valor.at(0);
    char ultimo = valor.at(valor.length() - 1);

    if(primeiro == '.' || primeiro == ',' || primeiro == ' ' ||
       ultimo == '.' || ultimo == ',' || ultimo == ' '){
        throw invalid_argument("O endereco nao pode iniciar ou terminar com ponto, virgula ou espaco.");
    }

    // Percorre a string validando caracteres e sequencias
    for(int i = 0; i < valor.length(); i++){
        char c = valor.at(i);

        // Valida caracteres permitidos: letra, digito, virgula, ponto ou espaco
        if(!isalnum(c) && c != '.' && c != ',' && c != ' '){
            throw invalid_argument("O endereco contem caractere invalido.");
        }

        // Verifica regras de sequencia (se não for o último caractere)
        if(i < valor.length() - 1){
            char proximo = valor.at(i + 1);

            // Regra: vírgula não pode ser seguida por vírgula ou ponto
            if(c == ',' && (proximo == ',' || proximo == '.')){
                throw invalid_argument("Virgula nao pode ser seguida por virgula ou ponto.");
            }

            // Regra: ponto não pode ser seguido por vírgula ou ponto
            if(c == '.' && (proximo == ',' || proximo == '.')){
                throw invalid_argument("Ponto nao pode ser seguido por virgula ou ponto.");
            }

            // Regra: espaço em branco é seguido por letra ou dígito
            if(c == ' ' && !isalnum(proximo)){
                throw invalid_argument("Espaco deve ser seguido por letra ou digito.");
            }
        }
    }
}

void Endereco::setValor(string valor){
    validar(valor);
    this->valor = valor;
}

string Endereco::getValor() const{
    return valor;
}

/************************************ DINHEIRO *************************************************/


void Dinheiro::validar(int valor){

    // Em centavos (int): 1 a 100.000.000
    if(valor < 1 || valor > 100000000){ 
        throw invalid_argument("O valor deve estar entre 1 e 100.000.000 centavos (R$ 0,01 a R$ 1.000.000,00)");
    }
}

void Dinheiro::setValor(int valor){
    validar(valor);
    this->valor = valor;
}

int Dinheiro::getValor() const{
    return valor;
}

#include <vector> // Necessário para a Data

// ... (Outras implementações de domínios)

/************************************** DATA *************************************************/

// Funções auxiliares para Data (pode deixar aqui no cpp)
int converterMes(string mes) {
    vector<string> meses = {"JAN", "FEV", "MAR", "ABR", "MAI", "JUN", 
                            "JUL", "AGO", "SET", "OUT", "NOV", "DEZ"};
    for(int i = 0; i < 12; i++) {
        if(mes == meses[i]) return i + 1;
    }
    return 0;
}

bool isBissexto(int ano) {
    return (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
}

void Data::validar(string valor) {
    if (valor.length() != 11) throw invalid_argument("Data invalida: Formato deve ser DD-MMM-AAAA.");
    if (valor[2] != '-' || valor[6] != '-') throw invalid_argument("Data invalida: Faltam hifens.");

    string sDia = valor.substr(0, 2);
    string sMes = valor.substr(3, 3);
    string sAno = valor.substr(7, 4);

    int dia, ano;
    try {
        dia = stoi(sDia);
        ano = stoi(sAno);
    } catch (...) { throw invalid_argument("Dia ou Ano nao numericos."); }

    if (ano < 2000 || ano > 2999) throw invalid_argument("Ano deve ser entre 2000 e 2999.");
    
    int mesNum = converterMes(sMes);
    if (mesNum == 0) throw invalid_argument("Mes invalido (Use JAN, FEV, etc).");

    int diasNoMes[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mesNum == 2 && isBissexto(ano)) diasNoMes[2] = 29;

    if (dia < 1 || dia > diasNoMes[mesNum]) throw invalid_argument("Dia invalido para o mes.");
}

void Data::setValor(string valor) {
    validar(valor);
    this->valor = valor;
}

string Data::getValor() const {
    return valor;
}

/************************************** CARTAO ***********************************************/

void Cartao::validar(string valor) {
    if (valor.length() != 16) throw invalid_argument("Cartao deve ter 16 digitos.");
    
    for(char c : valor) {
        if(!isdigit(c)) throw invalid_argument("Cartao deve conter apenas numeros.");
    }

    // Algoritmo de Luhn
    int soma = 0;
    bool dobrar = false; 
    for (int i = valor.length() - 1; i >= 0; i--) {
        int digito = valor[i] - '0';
        if (dobrar) {
            digito *= 2;
            if (digito > 9) digito -= 9;
        }
        soma += digito;
        dobrar = !dobrar;
    }

    if (soma % 10 != 0) throw invalid_argument("Cartao invalido (Digito verificador incorreto).");
}

void Cartao::setValor(string valor) {
    validar(valor);
    this->valor = valor;
}

string Cartao::getValor() const {
    return valor;
}


/********************************************************* PESSOA ********************************************************/

void Pessoa::setNome(const Nome& nome){
    this->nome = nome;
}

void Pessoa::setEmail(const Email& email){
    this->email = email;
}

Nome Pessoa::getNome() const{
    return nome;
}

Email Pessoa::getEmail() const{
    return email;
}

/********************************************************* HOSPEDE *******************************************************/

void Hospede::setEndereco(const Endereco& endereco){
    this->endereco = endereco;
}

void Hospede::setCartao(const Cartao& cartao){
    this->cartao = cartao;
}

Endereco Hospede::getEndereco() const{
    return endereco;
}

Cartao Hospede::getCartao() const{
    return cartao;
    }

/********************************************************* GERENTE *******************************************************/

void Gerente::setRamal(const Ramal& ramal){
    this->ramal = ramal;
}

void Gerente::setSenha(const Senha& senha){
    this->senha = senha;
}

Ramal Gerente::getRamal() const{
    return ramal;
}

Senha Gerente::getSenha() const{
    return senha;
}

/********************************************************* HOTEL *********************************************************/

void Hotel::setCodigo(const Codigo& codigo){
    this->codigo = codigo;
}

void Hotel::setNome(const Nome& nome){
    this->nome = nome;
}

void Hotel::setEndereco(const Endereco& endereco){
    this->endereco = endereco;
}

void Hotel::setTelefone(const Telefone& telefone){
    this->telefone = telefone;
}

Codigo Hotel::getCodigo() const{
    return codigo;
}

Nome Hotel::getNome() const{
    return nome;
}

Endereco Hotel::getEndereco() const{
    return endereco;
}

Telefone Hotel::getTelefone() const{
    return telefone;
}

/********************************************************* QUARTO ********************************************************/

void Quarto::setNumero(const Numero& numero){
    this->numero = numero;
}

void Quarto::setCapacidade(const Capacidade& capacidade){
    this->capacidade = capacidade;
}

void Quarto::setDiaria(const Dinheiro& diaria){
    this->diaria = diaria;
}

void Quarto::setRamal(const Ramal& ramal){
    this->ramal = ramal;
}

Numero Quarto::getNumero() const{
    return numero;
}

Capacidade Quarto::getCapacidade() const{
    return capacidade;
}

Dinheiro Quarto::getDiaria() const{
    return diaria;
}

Ramal Quarto::getRamal() const{
    return ramal;
}

/********************************************************* RESERVA *******************************************************/

void Reserva::setCodigo(const Codigo& codigo){
    this->codigo = codigo;
}


void Reserva::setChegada(const Data& chegada){
    this->chegada = chegada;
}

void Reserva::setPartida(const Data& partida){
    this->partida = partida;
}


void Reserva::setValor(const Dinheiro& valor){
    this->valor = valor;
}

Codigo Reserva::getCodigo() const{
    return codigo;
}


Data Reserva::getChegada() const{
    return chegada;
}


Data Reserva::getPartida() const{
    return partida;
}



Dinheiro Reserva::getValor() const{
    return valor;
}