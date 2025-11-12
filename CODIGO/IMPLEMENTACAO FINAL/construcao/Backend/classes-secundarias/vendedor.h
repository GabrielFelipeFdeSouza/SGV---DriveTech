//
//****************************************************************************************************
//                                  Cabeçalho da classe VENDEDOR:
//****************************************************************************************************
//

#ifndef VENDEDOR_H
#define VENDEDOR_H

#include<QString>

class Vendedor{

private:
    //---------------------------------------
    // Atributos do vendedor (Dados):
    //---------------------------------------

    QString nome;
    QString login;
    QString senha;
    int chave_primaria;

public:
    //---------------------------------------
    // Construtor e destrutor:
    //---------------------------------------

    Vendedor(QString nome,QString login, QString senha, int chave_primaria);
    ~Vendedor();

    //---------------------------------------
    // Geters e seters:
    //---------------------------------------

    QString getNome();
    QString getLogin();
    QString getSenha();
    int getChavePrimaria();

    void setNome(QString nome);
    void setLogin(QString login);
    void setSenha(QString senha);
    void setChavePrimaria(int chave_primaria);
};

#endif // VENDEDOR_H
