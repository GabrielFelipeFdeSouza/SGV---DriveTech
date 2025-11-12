#ifndef LISTAR_VENDAS_H
#define LISTAR_VENDAS_H

//
//****************************************************************************************************
//                                  Cabeçalho da tela LISTAR VENDAS:
//****************************************************************************************************
//

//Dependencias:
#include <QWidget>
#include "./Backend/classes-secundarias/venda.h"

namespace Ui {
class listar_vendas;
}

class listar_vendas : public QWidget
{
    Q_OBJECT

public:
    explicit listar_vendas(QWidget *parent = nullptr);
    ~listar_vendas();

private slots:
    void on_voltar_clicked();

private:
    Ui::listar_vendas *ui;

protected:
    void carregarTabela(); //Função que usando a base de dados constroi a tabela

    void adicionarVendaTabela(Venda *venda); //Insere um registro na tabela
};

#endif // LISTAR_VENDAS_H
