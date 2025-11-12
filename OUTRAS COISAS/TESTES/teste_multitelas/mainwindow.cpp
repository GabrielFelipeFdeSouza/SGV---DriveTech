#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "dialog.h"
#include <QTimer>
#include <QIcon>
#include <QPixmap>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateFrame);
    timer->start(16); // ~60 fps

    QPixmap logo(":/imgs/midia/Logo projeto.png");
    ui->label->setPixmap(logo);

}

void MainWindow::updateFrame()
{
    this->resize(size());
}

MainWindow::~MainWindow()
{
    delete ui;
}

/*void MainWindow::on_pushButton_clicked()
{
    if (!dialog) {
        dialog = new Dialog(this);

        // Garante que é uma janela independente, mas ainda pertence a 'this' como QObject
        dialog->setParent(this, Qt::Window);
        dialog->setAttribute(Qt::WA_DeleteOnClose, false);
        dialog->setWindowFlag(Qt::WindowStaysOnTopHint, false);
        dialog->setWindowModality(Qt::NonModal);

        connect(dialog, &QDialog::finished, this, [this]() {
            dialog->hide(); // apenas esconde
        });
    }

    if (!dialog->isVisible()) {
        dialog->show();
    } else {
        dialog->raise();
        dialog->activateWindow();
    }
}*/

