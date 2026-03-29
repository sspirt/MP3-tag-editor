#include "mainwindow.h"
#include "welcomewindow.h"
#include "filemanager.h"
#include "systemmessages.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QFile style(":/styles/style.qss");
    style.open(QFile::ReadOnly);
    QString styleString = style.readAll();
    style.close();
    WelcomeWindow w;
    MainWindow m;
    m.setStyleSheet(styleString);
    w.setStyleSheet(styleString);
    QObject::connect(&w, &WelcomeWindow::openMainWindow, [&](){
        m.show();
        w.close();
        m.openMainWindow();
    });
    w.show();
    return a.exec();
}

void MainWindow::closeEvent(QCloseEvent *event) {
    if (FileManager::file().isChanged) {
        Reply reply = saveChangesQuestionMessage("Сохранить изменения?", "Хотите сохранить изменения, внесенные в этот файл?");
        if (reply == Yes) {
            on_saveFileAction_triggered();
            event->accept();
        } else if (reply == No) {
            event->accept();
        } else if (reply == Cancel) {
            event->ignore();
        }
    } else {
        event->accept();
    }
}
