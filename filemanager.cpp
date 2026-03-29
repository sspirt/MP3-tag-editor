#include "filemanager.h"
#include "systemmessages.h"

bool FileManager::open() {
    QString openedFile;
    openedFile = QFileDialog::getOpenFileName(QApplication::activeWindow(), "Выберите MP3 файл", QDir::homePath(), "MP3 файлы (*.mp3);;Все файлы (*.*)");
    if (openedFile.isNull()) {
        return false;
    }
    fileName = openedFile;
    fileInfo = QFileInfo(fileName);
    isChanged = false;
    return true;
}

bool FileManager::openCover() {
    coverFileName = QFileDialog::getOpenFileName(QApplication::activeWindow(), "Выберите изображение для обложки", QDir::homePath(),
                    "Изображения (*.png *.jpg *.jpeg *.bmp);;Все файлы (*.*)");
    if (coverFileName.isNull()) {
        return false;
    }
    if (!coverPixmap.load(coverFileName)) {
        criticalMessage("Ошибка открытия обложки", "Не удалось загрузить выбранное изображение обложки. Убедитесь, что файл не поврежден и имеет формат изображения.");
        return false;
    }
    return true;
}

void FileManager::deleteCover() {
    if (!coverFileName.isEmpty()) {
        coverFileName.clear();
    }
    if (!coverPixmap.isNull()) {
        coverPixmap = QPixmap();
    }
}

void FileManager::storeCover(QPixmap pixmap) {
    coverPixmap = pixmap;
}

bool FileManager::saveNew() {
    newFileName = QFileDialog::getSaveFileName(QApplication::activeWindow(), "Сохранить MP3 как", QDir::homePath(), "MP3 файлы (*.mp3);;Все файлы (*.*)");
    if (newFileName.isNull()) {
        return false;
    }
    if (QFileInfo(newFileName).suffix() != "mp3") {
        if (questionMessage("Сохраненить как новый", "Вы пытаетесь сохранить теги в файл, не имеющий формат MP3, что может привести к его некорректному отображению и работе. Желаете продолжить?") == No) {
            return false;
        }
    }
    if (QFile::exists(newFileName)) {
        QFile::remove(newFileName);
    }
    if (!QFile::copy(fileName, newFileName)) {
        criticalMessage("Ошибка сохранения", "Не удалось создать новый файл в выбранной директории.");
        return false;
    }
    return true;
}

bool FileManager::canSave() {
    if (fileName.isNull()) {
        warningMessage("Ошибка сохранения", "Не удалось сохранить изменения. Файл не открыт.");
        return false;
    }
    if (fileInfo.suffix() != "mp3") {
        if (questionMessage("Сохранение изменений", "Выбранный Вами файл не имеет формат MP3. Попытка сохранить теги может привести к повреждению файла. Желаете продолжить?") == No) {
            return false;
        }
    }
    isChanged = false;
    return true;
}

QString FileManager::getNewFileName() {
    return newFileName;
}

QString FileManager::getFileName() {
    return fileName;
}

QFileInfo FileManager::getFileInfo() {
    return fileInfo;
}

QString FileManager::getCoverFileName() {
    return coverFileName;
}

QPixmap FileManager::getCoverPixmap() {
    return coverPixmap;
}
