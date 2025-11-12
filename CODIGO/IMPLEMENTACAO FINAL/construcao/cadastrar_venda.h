
#ifndef CADASTRAR_VENDA_H
#define CADASTRAR_VENDA_H

//
//****************************************************************************************************
//                                Cabeçalho da tela CADASTRO DE VENDAS:
//****************************************************************************************************
//

//Dependencias:
#include <QWidget>
#include "./Backend/classes-secundarias/venda.h"

namespace Ui {
class cadastrar_venda;
}

class cadastrar_venda : public QWidget
{
    Q_OBJECT

public:
    explicit cadastrar_venda(QWidget *parent = nullptr);
    ~cadastrar_venda();

private:
    Ui::cadastrar_venda *ui;
    int tipo_cliente;

protected:
    void mudarTipo(); //Muda o tipo de entrada CPF ou CNPJ

    int getTipoCliente();

    void setTipoCliente(int tipo_cliente);

    bool validar_cliente(); //Valida o cliente se esta na base de dados

    void construirComboModelo(); ///Função que constroi o combobox baseado nos veiculos

    bool validar_desconto(); //Valida se o desconto pode ser aplicado ao dado cliente

    static bool compararVendasPorData(Venda* a, Venda* b); //Função auxiliar do sort por data

    void cadastrar(); //Função que após verificações cadastrada a venda na base de dados

private slots:
    void on_voltar_clicked();

    void on_radioCpf_clicked();

    void on_radioCnpj_clicked();

    void on_entradaCpf_Cnpj_textChanged(const QString &arg1);

    void on_entradaTipo_currentTextChanged(const QString &arg1);

    void on_entradaDesconto_currentTextChanged(const QString &arg1);

    void on_entradaData_dateChanged(const QDate &date);

    void on_cadastrar_clicked();

    void on_entradaCpf_Cnpj_returnPressed();
};

#endif // CADASTRAR_VENDA_H
