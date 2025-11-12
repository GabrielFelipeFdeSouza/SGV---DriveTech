#ifndef PRINCIPAL_H
#define PRINCIPAL_H

//
//****************************************************************************************************
//                                 Cabeçalho da tela PRINCIPAL:
//****************************************************************************************************
//

//Dependencias:
#include <QWidget>

namespace Ui {
class principal;
}

class principal : public QWidget
{
    Q_OBJECT

public:
    explicit principal(QWidget *parent = nullptr);
    ~principal();

private slots:
    void on_sair_clicked();

    void on_irClientes_clicked();

    void on_irEstoque_clicked();

    void on_irVendas_clicked();

    void on_irListarVendas_clicked();

private:
    Ui::principal *ui;

protected:
    void closeEvent(QCloseEvent *event) override; //Evento de fechamento de tela
    bool operacaoEmAndamento = false; //Variavel para operar o congelamento
};

#endif // PRINCIPAL_H
