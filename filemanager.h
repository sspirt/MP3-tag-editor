#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <QFileDialog>
#include <QApplication>

class FileManager {
public:
    static FileManager& file() {
        static FileManager f;
        return f;
    }
    QString getFileName();
    QFileInfo getFileInfo();
    QString getNewFileName();
    QString getCoverFileName();
    QPixmap getCoverPixmap();
    bool open();
    bool openCover();
    void deleteCover();
    void storeCover(QPixmap pixmap);
    bool canSave();
    bool saveNew();
    bool isChanged;

private:
    QString newFileName;
    QString fileName;
    QFileInfo fileInfo;
    QString coverFileName;
    QPixmap coverPixmap;
};

#endif // FILEMANAGER_H
