/*
---------------------------------------------------------------------------------------------------
|                             DRIVE TECH - Sistema de vendas integrado.                           |
|                          Trabalho Final da disciplina de POO da UTFPR/AP.                       |
---------------------------------------------------------------------------------------------------
| Autores: Gabriel Felipe F. de Souza (2669480) E Thiago André Mattos Málaga (2669641)            |
| Professora: Tamara Angélica Baldo                                                               |
| Data:       02/11/2025                  Ultima modificação: 11/11/2025                          |
| Versão:     1.2                                                                                 |
---------------------------------------------------------------------------------------------------
*/

//Dependencias:
#include "login.h"
#include "./Backend/classes-primarias/gerenciador.h"
#include <QApplication>
#include <QIcon>
#include <QFile>
#include <QTextStream>

//
//****************************************************************************************************
//                              Implementação da MAIN do programa:
//****************************************************************************************************
//

Gerenciador* Gerenciador::p_instace=nullptr; //Anular instancia antes da primeira instanciacao (Padrao Singleton)

int main(int argc, char *argv[])
{

    qputenv("QT_QPA_PLATFORM", "xcb"); //Muda a forma do programa executar no SO para ubuntu / mint

    QApplication a(argc, argv);

    //Carrega o Arquivo de estilo básico e comum:
    QFile styleFile(":/styles/styles-base.qss"); //Caminho no .qrc
    if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
        QTextStream stream(&styleFile);
        QString styleSheet = stream.readAll();
        a.setStyleSheet(styleSheet); //Aplica em toda a aplicação
        styleFile.close();
    }

    Login w;
    w.setWindowIcon(QIcon(":/imgs/Imagens/Logo sem nome.png")); //Seta o icone da tela principal
    Gerenciador::getPinstance(); //Gera a unica instancia do gerenciador (Padrao Singleton)
    w.show();

    int return_app = a.exec(); //Executa todo o programa

    delete Gerenciador::getPinstance(); //Chama o destrutor do gerenciador

    return return_app; //Retorna o codigo de execução do programa e finaliza ele
}
