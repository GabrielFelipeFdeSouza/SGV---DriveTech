//Dependencias:
#include "login.h"
#include "./ui_login.h"
#include <qicon.h>
#include "./Backend/classes-primarias/gerenciador.h"
#include <QMessageBox>
#include <QString>
#include <QDebug>
#include <QApplication>
#include "principal.h"
#include <QScreen>

//
//****************************************************************************************************
//                             Implementação da tela / métodos LOGIN:
//****************************************************************************************************
//

//---------------------------------------
//       Construtror e destrutor:
//---------------------------------------

Login::Login(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Login)
{
    ui->setupUi(this);
    setWindowFlags(windowFlags() & ~Qt::WindowMaximizeButtonHint); //Flag que desabilita o botao de maximizar
    ui->botaoLogar->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao
    ui->botaoLimpar->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao
    ui->mostrarSenha->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do checkbox


    //Centraliza a tela ao abrir ela:
    QRect screenGeometry = QGuiApplication::primaryScreen()->geometry();
    int x = (screenGeometry.width() - this->width()) / 2;
    int y = (screenGeometry.height() - this->height()) / 2;
    this->move(x, y);
}

Login::~Login()
{
    delete ui;
}

//---------------------------------------
//            Slots da UI:
//---------------------------------------

void Login::on_mostrarSenha_toggled(bool checked)
{
    //Verifica o estado do checkbox e troca o tipo de entrada do campo de senha:
    if (checked) {
        ui->entradaSenha->setEchoMode(QLineEdit::Normal);
    } else {
        ui->entradaSenha->setEchoMode(QLineEdit::Password);
    }
}

void Login::on_botaoLimpar_clicked()
{
    //Limpa os campos de entrada:
    ui->entradaLogin->clear();
    ui->entradaSenha->clear();
}

void Login::on_botaoLogar_clicked()
{
    Login::executarLogin(); //Conexão de evento
}

void Login::on_entradaLogin_returnPressed()
{
    ui->entradaSenha->setFocus(); //Coloca o foco no campo de senha
}

void Login::on_entradaSenha_returnPressed()
{
    Login::executarLogin(); //Conexão de evento
}

//---------------------------------------
//         Métodos especiais:
//---------------------------------------

//Função que realiza login:
void Login::executarLogin(){
    try {
        //Captura os campos:
        QString login = ui->entradaLogin->text();
        QString senha = ui->entradaSenha->text();

        bool sucesso = Gerenciador::getPinstance()->fazerLogin(login, senha); //Tenta fazer o login pelo gerenciador

        //Se não conseguiu logar retorna um erro:
        if (!sucesso) {
            Gerenciador::getPinstance()->setTentativasLogin(Gerenciador::getPinstance()->getTentativasLogin() + 1);
            throw std::runtime_error("Login ou senha incorretos.");
        }

        //Se chegou aqui, login foi bem-sucedido, mudança para tela principal:
        qDebug() << "[GERENCIADOR]: Login realizado com sucesso! Bem vindo:" << Gerenciador::getPinstance()->getNomeVendedorLogado();
        QMessageBox::information(this, "Sucesso", QString("Login realizado com sucesso! Bem vindo %1.").arg(Gerenciador::getPinstance()->getNomeVendedorLogado()));

        //Criar a tela principal:
        principal* telaPrincipal = new principal();

        //Mostrar a tela principal:
        telaPrincipal->show();

        //Fecha a tela de login:
        this->close();
    }

    //Tratamentos:
    catch (const std::exception &e) {
        //Verifica se exedeu as 3 tentativas:
        if(Gerenciador::getPinstance()->getTentativasLogin() >= 3){
            qDebug() << "[GERENCIADOR]: Erro de login: " << e.what() << "3 tentativas executadas. Fechando o programa.";
            QMessageBox::critical(this, "Erro de login", QString("%1 3 tentativas executadas. Fechando o programa.").arg(e.what()));
            QApplication::quit();
        } else{
            qDebug() << "[GERENCIADOR]: Erro de login: " << e.what() << "Tentativa " << Gerenciador::getPinstance()->getTentativasLogin() << " / 3.";
            QMessageBox::warning(this, "Erro de login", QString("%1 Tentativa %2 / 3.").arg(e.what()).arg(Gerenciador::getPinstance()->getTentativasLogin()));
        }
    }
    catch (...) {
        qDebug() << "[GERENCIADOR]: Ocorreu um erro inesperado durante o login.";
        QMessageBox::critical(this, "Erro desconhecido", "Ocorreu um erro inesperado durante o login.");
    }
}
