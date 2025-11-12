//
//****************************************************************************************************
//                                  Cabeçalho da classe VENDA:
//****************************************************************************************************
//

#ifndef VENDA_H
#define VENDA_H

#include <QString>
#include <QDate>

class Venda{

private:
    //---------------------------------------
    // Atributos da venda (Dados):
    //---------------------------------------

    int chave_primaria_cliente; //Referencia o cliente que fez a compra
    int chave_primaria_vendedor; //Referencia o vendedor que fez a venda
    int chave_primaria_veiculo; //Referencia o veiculo objeto da venda
    double desconto;
    QString filial;
    double valor_final;
    double valor_entrada;
    QString formaPagamento;
    int chave_primaria;
    QDate data;

public:
    //---------------------------------------
    // Construtor e destrutor:
    //---------------------------------------

    Venda(int chave_primaria_cliente, int chave_primaria_vendedor, int chave_primaria_veiculo, double desconto, QString filial, double valor_final, double valor_entrada, QString formaPagamento, int chave_primaria, QDate data);
    ~Venda();

    //---------------------------------------
    // Geters e seters:
    //---------------------------------------

    int getChavePrimariaCliente();
    int getChavePrimariaVendedor();
    int getChavePrimariaVeiculo();
    double getDesconto();
    QString getFilial();
    double getValorFinal();
    double getValorEntrada();
    QString getFormaPagamento();
    int getChavePrimaria();
    QDate getData();


    void setChavePrimariaCliente(int chave_primaria_cliente);
    void setChavePrimariaVendedor(int chave_primaria_vendedor);
    void setChavePrimariaVeiculo(int chave_primaria_veiculo);
    void setDesconto(double desconto);
    void setFilial(QString filial);
    void setValorFinal(double valor_final);
    void setValorEntrada(double valor_entrada);
    void setFormaPagamento(QString formaPagamento);
    void setChavePrimaria(int chave_primaria);
    void setData(QDate data);
};

#endif // VENDA_H
