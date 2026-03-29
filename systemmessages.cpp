#include "systemmessages.h"

void criticalMessage(QString title, QString text) {
    QMessageBox::critical(QApplication::activeWindow(), title, text);
}

void warningMessage(QString title, QString text) {
    QMessageBox::warning(QApplication::activeWindow(), title, text);
}

Reply saveChangesQuestionMessage(QString title, QString text) {
    QMessageBox messageBox;
    messageBox.setWindowTitle(title);
    messageBox.setText(text);
    QPushButton *buttonYes = messageBox.addButton("Сохранить", QMessageBox::YesRole);
    QPushButton *buttonNo = messageBox.addButton("Не сохранять", QMessageBox::NoRole);
    messageBox.addButton("Отмена", QMessageBox::RejectRole);
    messageBox.setDefaultButton(buttonYes);
    messageBox.exec();
    QAbstractButton *clickedButton = messageBox.clickedButton();
    if (clickedButton == (QAbstractButton*)buttonYes) {
        return Yes;
    } else if (clickedButton == (QAbstractButton*)buttonNo) {
        return No;
    }
    return Cancel;
}

Reply questionMessage(QString title, QString text) {
    QMessageBox messageBox;
    messageBox.setWindowTitle(title);
    messageBox.setText(text);
    QPushButton *buttonYes = messageBox.addButton("Да", QMessageBox::YesRole);
    QPushButton *buttonCancel = messageBox.addButton("Отмена", QMessageBox::RejectRole);
    messageBox.setDefaultButton(buttonCancel);
    messageBox.exec();
    QAbstractButton *clickedButton = messageBox.clickedButton();
    if (clickedButton == (QAbstractButton*)buttonYes) {
        return Yes;
    }
    return No;
}
