#ifndef LISTAR_ESTOQUE_H
#define LISTAR_ESTOQUE_H

//
//****************************************************************************************************
//                                  Cabeçalho da tela LISTAR ESTOQUE:
//****************************************************************************************************
//

//Dependencias:
#include <QWidget>
#include "./Backend/classes-secundarias/veiculo.h"

namespace Ui {
class listar_estoque;
}

class listar_estoque : public QWidget
{
    Q_OBJECT

public:
    explicit listar_estoque(QWidget *parent = nullptr);
    ~listar_estoque();

private slots:
    void on_voltar_clicked();

    void on_listar_clicked();

    void on_entradaModelo_returnPressed();

private:
    Ui::listar_estoque *ui;

protected:
    void carregarTabela(); //Função que usa a base de dados para criar a tabela

    void adicionarVeiculoTabela(Veiculo* veiculo); //Função que insere um registro na tabela
};

#endif // LISTAR_ESTOQUE_H
