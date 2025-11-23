#ifndef ENTIDADES_HPP
#define ENTIDADES_HPP

#include "dominios.hpp" // Necessário para compor as entidades

using namespace std;

// ========================================================================
// CLASSE BASE: PESSOA
// Atributos: Nome, Email (PK)
// ========================================================================
class Pessoa {
protected:
    Nome nome;
    Email email; // Chave Primária (PK)

public:
    // Métodos Setters
    void setNome(const Nome& nome);
    void setEmail(const Email& email);

    // Métodos Getters
    Nome getNome() const;
    Email getEmail() const;
};

// ========================================================================
// ENTIDADE: HÓSPEDE (Herda de Pessoa)
// Atributos Específicos: Endereço, Cartão
// ========================================================================
class Hospede : public Pessoa {
private:
    Endereco endereco;
//    Cartao cartao;

public:
    // Métodos Setters
    void setEndereco(const Endereco& endereco);
//    void setCartao(const Cartao& cartao);

    // Métodos Getters
    Endereco getEndereco() const;
//    Cartao getCartao() const;
};

// ========================================================================
// ENTIDADE: GERENTE (Herda de Pessoa)
// Atributos Específicos: Ramal, Senha
// ========================================================================
class Gerente : public Pessoa {
private:
    Ramal ramal;
    Senha senha;

public:
    // Métodos Setters
    void setRamal(const Ramal& ramal);
    void setSenha(const Senha& senha);

    // Métodos Getters
    Ramal getRamal() const;
    Senha getSenha() const;
};

// ========================================================================
// ENTIDADE: HOTEL
// Atributos: Código (PK), Nome, Endereço, Telefone
// ========================================================================
class Hotel {
private:
    Codigo codigo; // Chave Primária (PK)
    Nome nome;
    Endereco endereco;
    Telefone telefone;

public:
    // Métodos Setters
    void setCodigo(const Codigo& codigo);
    void setNome(const Nome& nome);
    void setEndereco(const Endereco& endereco);
    void setTelefone(const Telefone& telefone);

    // Métodos Getters
    Codigo getCodigo() const;
    Nome getNome() const;
    Endereco getEndereco() const;
    Telefone getTelefone() const;
};

// ========================================================================
// ENTIDADE: QUARTO
// Atributos: Número, Capacidade, Diária, Ramal
// ========================================================================
class Quarto {
private:
    Numero numero;
    Capacidade capacidade;
    Dinheiro diaria; 
    Ramal ramal;

public:
    // Métodos Setters
    void setNumero(const Numero& numero);
    void setCapacidade(const Capacidade& capacidade);
    void setDiaria(const Dinheiro& diaria);
    void setRamal(const Ramal& ramal);

    // Métodos Getters
    Numero getNumero() const;
    Capacidade getCapacidade() const;
    Dinheiro getDiaria() const;
    Ramal getRamal() const;
};

// ========================================================================
// ENTIDADE: RESERVA
// Atributos: Código (PK), Chegada, Partida, Valor
// ========================================================================
class Reserva {
private:
    Codigo codigo;
//    Data chegada;
//    Data partida;
    Dinheiro valor; 

public:
    // Métodos Setters
    void setCodigo(const Codigo& codigo);
//    void setChegada(const Data& chegada);
//    void setPartida(const Data& partida);
    void setValor(const Dinheiro& valor);

    // Métodos Getters
    Codigo getCodigo() const;
//    Data getChegada() const;
//    Data getPartida() const;
    Dinheiro getValor() const;
};

#endif // ENTIDADES_HPP