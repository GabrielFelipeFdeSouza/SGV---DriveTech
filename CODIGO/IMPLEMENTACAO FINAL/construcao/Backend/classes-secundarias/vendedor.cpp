#include "vendedor.h"

//
//****************************************************************************************************
//                            Implementação dos métodos da classe VENDEDOR:
//****************************************************************************************************
//

Vendedor::Vendedor(QString nome,QString login, QString senha, int chave_primaria){
    setLogin(login);
    setNome(nome);
    setSenha(senha);
    setChavePrimaria(chave_primaria);
}

Vendedor::~Vendedor(){

}

QString Vendedor::getNome(){
    return this->nome;
}

QString Vendedor::getLogin(){
    return this->login;
}

QString Vendedor::getSenha(){
    return this->senha;
}

int Vendedor::getChavePrimaria(){
    return this->chave_primaria;
}

void Vendedor::setNome(QString nome){
    this->nome = nome;
}

void Vendedor::setLogin(QString login){
    this->login = login;
}

void Vendedor::setSenha(QString senha){
    this->senha = senha;
}

void Vendedor::setChavePrimaria(int chave_primaria){
    this->chave_primaria = chave_primaria;
}
