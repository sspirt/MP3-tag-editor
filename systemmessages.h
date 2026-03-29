#ifndef SYSTEMMESSAGES_H
#define SYSTEMMESSAGES_H

#include <QMessageBox>
#include <QApplication>

enum Reply {
    Yes, No, Cancel
};

void criticalMessage(QString title, QString text);
void warningMessage(QString title, QString text);
Reply saveChangesQuestionMessage(QString title, QString text);
Reply questionMessage(QString title, QString text);

#endif // SYSTEMMESSAGES_H
