#ifndef LOGIN_H
#define LOGIN_H

//
//****************************************************************************************************
//                                   Cabeçalho da tela LOGIN:
//****************************************************************************************************
//

//Dependencias:
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class Login;
}
QT_END_NAMESPACE

class Login : public QMainWindow
{
    Q_OBJECT

public:
    Login(QWidget *parent = nullptr);
    ~Login();

private slots:
    void on_mostrarSenha_toggled(bool checked);

    void on_botaoLimpar_clicked();

    void on_botaoLogar_clicked();

    void on_entradaLogin_returnPressed();

    void on_entradaSenha_returnPressed();

private:
    Ui::Login *ui;

    void executarLogin(); //Função para realizar o login
};
#endif // LOGIN_H
