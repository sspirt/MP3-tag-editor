#include "welcomewindow.h"
#include "ui_welcomewindow.h"
#include "filemanager.h"

WelcomeWindow::WelcomeWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::WelcomeWindow)
{
    ui->setupUi(this);
    ui->nameLabel->setFocus();
}

WelcomeWindow::~WelcomeWindow()
{
    delete ui;
}

void WelcomeWindow::on_exitAction_triggered()
{
    QApplication::exit(0);
}


void WelcomeWindow::on_openFileAction_triggered()
{
    if (FileManager::file().open()) {
        emit openMainWindow();
    }
}


void WelcomeWindow::on_minimizeAction_triggered()
{
    this->showMinimized();
}

