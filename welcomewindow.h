#ifndef WELCOMEWINDOW_H
#define WELCOMEWINDOW_H

#include <QMainWindow>

namespace Ui {
class WelcomeWindow;
}

class WelcomeWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit WelcomeWindow(QWidget *parent = nullptr);
    ~WelcomeWindow();

private slots:
    void on_exitAction_triggered();
    void on_openFileAction_triggered();

    void on_minimizeAction_triggered();

private:
    Ui::WelcomeWindow *ui;

signals:
    void openMainWindow();
};

#endif // WELCOMEWINDOW_H
