#include "venda.hpp"

//
//****************************************************************************************************
//                            Implementação dos métodos da classe VENDA:
//****************************************************************************************************
//

Venda::Venda(int chave_primaria_cliente, int chave_primaria_vendedor, int chave_primaria_veiculo, double desconto, string filial, double valor_final, double valor_entrada, string status, int chave_primaria)
{
    setChavePrimariaCliente(chave_primaria_cliente);
    setChavePrimariaVendedor(chave_primaria_vendedor);
    setChavePrimariaVeiculo(chave_primaria_veiculo);
    setDesconto(desconto);
    setFilial(filial);
    setValorFinal(valor_final);
    setValorEntrada(valor_entrada);
    setStatus(status);
    setChavePrimaria(chave_primaria);
}

Venda::~Venda()
{
}

int Venda::getChavePrimariaCliente(){
    return this->chave_primaria_cliente; 
}

int Venda::getChavePrimariaVendedor(){ 
    return this->chave_primaria_vendedor; 
}

int Venda::getChavePrimariaVeiculo(){ 
    return this->chave_primaria_veiculo; 
}

double Venda::getDesconto(){ 
    return this->desconto; 
}

string Venda::getFilial(){ 
    return this->filial; 
}

double Venda::getValorFinal(){ 
    return this->valor_final; 
}

double Venda::getValorEntrada(){ 
    return this->valor_entrada; 
}

string Venda::getStatus(){ 
    return this->status; 
}

int Venda::getChavePrimaria(){
    return this->chave_primaria;
}

void Venda::setChavePrimariaCliente(int chave_primaria_cliente){
    this->chave_primaria_cliente = chave_primaria_cliente;
}

void Venda::setChavePrimariaVendedor(int chave_primaria_vendedor){
    this->chave_primaria_vendedor = chave_primaria_vendedor;
}

void Venda::setChavePrimariaVeiculo(int chave_primaria_veiculo){
    this->chave_primaria_veiculo = chave_primaria_veiculo;
}

void Venda::setDesconto(double desconto){
    this->desconto = desconto;
}

void Venda::setFilial(string filial){
    this->filial = filial;
}

void Venda::setValorFinal(double valor_final){
    this->valor_final = valor_final;
}

void Venda::setValorEntrada(double valor_entrada){
    this->valor_entrada = valor_entrada;
}

void Venda::setStatus(string status){
    this->status = status;
}

void Venda::setChavePrimaria(int chave_primaria){
    this->chave_primaria = chave_primaria;
}