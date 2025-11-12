#include "venda.h"

//
//****************************************************************************************************
//                            Implementação dos métodos da classe VENDA:
//****************************************************************************************************
//

Venda::Venda(int chave_primaria_cliente, int chave_primaria_vendedor, int chave_primaria_veiculo, double desconto, QString filial, double valor_final, double valor_entrada, QString formaPagamento, int chave_primaria, QDate data)
{
    setChavePrimariaCliente(chave_primaria_cliente);
    setChavePrimariaVendedor(chave_primaria_vendedor);
    setChavePrimariaVeiculo(chave_primaria_veiculo);
    setDesconto(desconto);
    setFilial(filial);
    setValorFinal(valor_final);
    setValorEntrada(valor_entrada);
    setFormaPagamento(formaPagamento);
    setChavePrimaria(chave_primaria);
    setData(data);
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

QString Venda::getFilial(){
    return this->filial;
}

double Venda::getValorFinal(){
    return this->valor_final;
}

double Venda::getValorEntrada(){
    return this->valor_entrada;
}

QString Venda::getFormaPagamento(){
    return this->formaPagamento;
}

int Venda::getChavePrimaria(){
    return this->chave_primaria;
}

QDate Venda::getData(){
    return this->data;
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

void Venda::setFilial(QString filial){
    this->filial = filial;
}

void Venda::setValorFinal(double valor_final){
    this->valor_final = valor_final;
}

void Venda::setValorEntrada(double valor_entrada){
    this->valor_entrada = valor_entrada;
}

void Venda::setFormaPagamento(QString formaPagamento){
    this->formaPagamento = formaPagamento;
}

void Venda::setChavePrimaria(int chave_primaria){
    this->chave_primaria = chave_primaria;
}

void Venda::setData(QDate data){
    this->data = data;
}
