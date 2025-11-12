#ifndef CADLIST_CLIENTE_H
#define CADLIST_CLIENTE_H

//
//****************************************************************************************************
//                                Cabeçalho da tela CAD_LITS CLIENTE:
//****************************************************************************************************
//

//Dependencias:
#include <QWidget>
#include <QKeyEvent>
#include "./Backend/classes-secundarias/cliente.h"

namespace Ui {
class CadLIst_Cliente;
}

class CadLIst_Cliente : public QWidget
{
    Q_OBJECT

public:
    explicit CadLIst_Cliente(QWidget *parent = nullptr);
    ~CadLIst_Cliente();

private slots:
    void on_voltar_clicked();

    void on_radioCpf_clicked();

    void on_radioCnpj_clicked();

    void on_cadastrar_clicked();

    void on_entradaNome_returnPressed();

    void on_entradaCpf_Cnpj_returnPressed();

private:
    Ui::CadLIst_Cliente *ui;
    int tipo_cliente;

protected:
    void mudarTipo(); //Muda o tipo de entrada CPF ou CNPJ

    int getTipoCliente();

    void setTipoCliente(int tipo_cliente);

    void adicionarClienteTabela(Cliente* cliente_tabela); //Adiciona um registro de cliente na tabela

    void carregarTabela(); //Constroi a tabela usando a base de dados

    void cadastrar(); //Função que cadastra o cliente novo na base de dados
};

QString limparCpfCnpj(const QString entrada); //Função de limpeza de campos cpf e cnpj

#endif // CADLIST_CLIENTE_H

