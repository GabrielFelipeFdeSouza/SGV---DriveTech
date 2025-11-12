//Dependencias:
#include "principal.h"
#include "./ui_principal.h"
#include "./Backend/classes-primarias/gerenciador.h"
#include <QApplication>
#include "cadlist_cliente.h"
#include <QCloseEvent>
#include "listar_estoque.h"
#include "cadastrar_venda.h"
#include <QScreen>
#include "listar_vendas.h"

//
//****************************************************************************************************
//                           Implementação da tela / métodos PRINCIPAL:
//****************************************************************************************************
//

//---------------------------------------
//        Construtor e destrutor:
//---------------------------------------

principal::principal(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::principal)
{
    ui->setupUi(this);
    setWindowFlags(windowFlags() & ~Qt::WindowMaximizeButtonHint); //Flag que desabilita o botao de maximizar
    ui->nome->setText(Gerenciador::getPinstance()->getNomeVendedorLogado()); //Pega o nome do vendedor logado e coloca na label embaixo da img

    ui->irClientes->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao
    ui->irEstoque->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao
    ui->irListarVendas->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao
    ui->irVendas->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao
    ui->sair->setCursor(Qt::PointingHandCursor); //Coloca o cursor para mao em cima do botao

    //Centraliza a tela ao abrir ela:
    QRect screenGeometry = QGuiApplication::primaryScreen()->geometry();
    int x = (screenGeometry.width() - this->width()) / 2;
    int y = (screenGeometry.height() - this->height()) / 2;
    this->move(x, y);
}

principal::~principal()
{
    delete ui;
}

//---------------------------------------
//             Slots da UI:
//---------------------------------------

void principal::on_sair_clicked()
{
    QApplication::quit();
}

//Configuração do evento de fechamento de tela:
void principal::closeEvent(QCloseEvent *event)
{
    //Se o software tiver com outra tela secundária aberta desabilita o botão de saida da tela principal:
    if (this->operacaoEmAndamento) {
        event->ignore();
    } else {
        event->accept();
    }
}

void principal::on_irClientes_clicked()
{
    //Criar a tela de gerenciamento dos clientes e seta sua flag de destrução:
    CadLIst_Cliente* tela_cadastro_listar_clientes = new CadLIst_Cliente();
    tela_cadastro_listar_clientes->setAttribute(Qt::WA_DeleteOnClose);

    this->setEnabled(false); //Congela a tela principal
    this->operacaoEmAndamento = true; //Seta a variavel local de operações para true

    connect(tela_cadastro_listar_clientes, &CadLIst_Cliente::destroyed, this, [this]() {
        this->setEnabled(true); //Reativa ao fechar a tela de clientes
        this->operacaoEmAndamento = false;
    }); //Coneção de eventos, destrução da tela de clientes e retorno para a principal

    tela_cadastro_listar_clientes->show(); //Exibe a tela de gerenciamento de clientes
}

void principal::on_irEstoque_clicked()
{
    //Criar a tela de gerenciamento dos clientes e seta sua flag de destrução:
    listar_estoque* tela_listagem_estoque = new listar_estoque();
    tela_listagem_estoque->setAttribute(Qt::WA_DeleteOnClose);

    this->setEnabled(false); //Congela a tela principal
    this->operacaoEmAndamento = true; //Seta a variavel local de operações para true

    connect(tela_listagem_estoque, &listar_estoque::destroyed, this, [this]() {
        this->setEnabled(true); //Reativa ao fechar a tela de estoque
        this->operacaoEmAndamento = false;
    }); //Coneção de eventos, destrução da tela de estoque e retorno para a principal

    tela_listagem_estoque->show(); //Exibe a tela de listagem de estoque
}

void principal::on_irVendas_clicked()
{
    //Criar a tela de cadastro das vendas e seta sua flag de destrução:
    cadastrar_venda* tela_cadastrar_venda = new cadastrar_venda();
    tela_cadastrar_venda->setAttribute(Qt::WA_DeleteOnClose);

    this->setEnabled(false); //Congela a tela principal
    this->operacaoEmAndamento = true; //Seta a variavel local de operações para true

    connect(tela_cadastrar_venda, &cadastrar_venda::destroyed, this, [this]() {
        this->setEnabled(true); //Reativa ao fechar a tela de vendas
        this->operacaoEmAndamento = false;
    }); //Coneção de eventos, destrução da tela de vendas e retorno para a principal

    tela_cadastrar_venda->show(); //Exibe a tela de cadastrar vendas
}

void principal::on_irListarVendas_clicked()
{
    //Criar a tela de listagem das vendas e seta sua flag de destrução:
    listar_vendas* tela_listar_vendas = new listar_vendas();
    tela_listar_vendas->setAttribute(Qt::WA_DeleteOnClose);

    this->setEnabled(false); //Congela a tela principal
    this->operacaoEmAndamento = true; //Seta a variavel local de operações para true

    connect(tela_listar_vendas, &listar_vendas::destroyed, this, [this]() {
        this->setEnabled(true); //Reativa ao fechar a tela de listagem de vendas
        this->operacaoEmAndamento = false;
    }); //Coneção de eventos, destrução da tela de vendas e retorno para a principal

    tela_listar_vendas->show(); //Exibe a tela de listagem de vendas
}
