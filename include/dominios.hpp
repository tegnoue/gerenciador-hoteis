#ifndef DOMINIOS_HPP
#define DOMINIOS_HPP
#include <stdexcept>
#include <string>

using namespace std;

class Capacidade{
    private:
        int valor;
        
        void validar(int valor);

    public:
        void setValor(int valor);
        int getValor() const;
};


class Codigo{
    private:
    string valor;
    void validar(string valor);

    public:
    void setValor(string valor);
    string getValor() const;
};


class Telefone{
    private:
        string valor;
        void validar(string valor);
    
    public:
        void setValor(string valor);
        string getValor() const;
};

class Nome{
    private:
        string valor;
        void validar(string valor);
    
    public:
        void setValor(string valor);
        string getValor() const;
};

class Senha{
    private:
        string valor;
        void validar(string valor);
    
    public:
        void setValor(string valor);
        string getValor() const;
};

class Email{
    private:
        string valor;
        void validar(string valor);
    
    public:
        void setValor(string valor);
        string getValor() const;
};

class Endereco{
    private:
        string valor;
        void validar(string valor);
    
    public:
        void setValor(string valor);
        string getValor() const;
};

class Numero{
    private:
        int valor;
        void validar(int valor);
    
    public:
        void setValor(int valor);
        int getValor() const;
};

class Dinheiro{
    private:
        int valor;
        void validar(int valor);
    
    public:
        void setValor(int valor);
        int getValor() const;
};

class Ramal{
    private:
        int valor;
        void validar(int valor);
    
    public:
        void setValor(int valor);
        int getValor() const;
};

class Data {
private:
    string valor;
    void validar(string valor);
public:
    void setValor(string valor);
    string getValor() const;
};

class Cartao {
private:
    string valor;
    void validar(string valor);
public:
    void setValor(string valor);
    string getValor() const;
};
#endif