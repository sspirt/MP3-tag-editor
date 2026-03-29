#include "mainwindow.h"
#include "filemanager.h"
#include "systemmessages.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    if (auto w = window()->windowHandle()) {
        connect(w, &QWindow::windowStateChanged, this, [this](Qt::WindowState state){
            if (state & Qt::WindowFullScreen) {
                ui->fullScreenAction->setText("Выйти из полноэкранного режима");
            } else {
                ui->fullScreenAction->setText("Перейти в полноэкранный режим");
            }
        });
    }
    player = new Player(this);
    connect(player, &QMediaPlayer::durationChanged, this, &MainWindow::onPlayerDurationChanged);
    connect(player, &QMediaPlayer::positionChanged, this, &MainWindow::onPlayerPositionChanged);
    connect(ui->titleLineEdit, &QLineEdit::textEdited, this, &MainWindow::checkIfTagsChanged);
    connect(ui->artistLineEdit, &QLineEdit::textEdited, this, &MainWindow::checkIfTagsChanged);
    connect(ui->albumLineEdit, &QLineEdit::textEdited, this, &MainWindow::checkIfTagsChanged);
    connect(ui->genreLineEdit, &QLineEdit::textEdited, this, &MainWindow::checkIfTagsChanged);
    connect(ui->yearSpinBox, &QSpinBox::valueChanged, this, &MainWindow::checkIfTagsChanged);
    connect(ui->trackSpinBox, &QSpinBox::valueChanged, this, &MainWindow::checkIfTagsChanged);
    connect(ui->commentLineEdit, &QLineEdit::textEdited, this, &MainWindow::checkIfTagsChanged);
    connect(ui->saveFileAction, &QAction::changed, this, [this](){
        ui->saveFileButton->setEnabled(ui->saveFileAction->isEnabled());
        ui->saveNewFileAction->setEnabled(ui->saveFileAction->isEnabled());
        ui->resetAction->setEnabled(ui->saveFileAction->isEnabled());
    });
    connect(ui->saveNewFileAction, &QAction::changed, this, [this](){
        ui->saveNewFileButton->setEnabled(ui->saveNewFileAction->isEnabled());
    });
    connect(ui->resetAction, &QAction::changed, this, [this](){
        ui->resetButton->setEnabled(ui->resetAction->isEnabled());
    });
    connect(ui->playAction, &QAction::changed, this, [this]{
        ui->playButton->setEnabled(ui->playAction->isEnabled());
    });
    connect(ui->stopAction, &QAction::changed, this, [this]{
        ui->stopButton->setEnabled(ui->stopAction->isEnabled());
    });
    ui->yearSpinBox->setMaximum(QDate::currentDate().year());
    ui->fileLineEdit->setFocus();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::checkIfTagsChanged() {
    Mp3Tags currentTags = saveTags();
    FileManager::file().isChanged = *originalTags != currentTags;
    ui->saveFileAction->setEnabled(FileManager::file().isChanged);
}

Mp3Tags MainWindow::saveTags() {
    Mp3Tags tags;
    tags.title = ui->titleLineEdit->text();
    tags.artist = ui->artistLineEdit->text();
    tags.album = ui->albumLineEdit->text();
    tags.genre = ui->genreLineEdit->text();
    tags.year = ui->yearSpinBox->value();
    tags.track = ui->trackSpinBox->value();
    tags.comment = ui->commentLineEdit->text();
    tags.cover = FileManager::file().getCoverPixmap();
    return tags;
}

QString MainWindow::formatTime(qint64 ms) {
    if (ms <= 0) {
        return QString("00:00");
    }
    qint64 seconds = ms / 1000;
    qint64 hh = seconds / 3600;
    qint64 mm = (seconds % 3600) / 60;
    qint64 ss = seconds % 60;
    if (hh > 0) {
        return QString::asprintf("%lld:%02lld:%02lld", hh, mm, ss);
    }
    return QString::asprintf("%02lld:%02lld", mm, ss);
}

void MainWindow::openMainWindow() {
    ui->openCoverButton->setEnabled(true);
    ui->fileLineEdit->setText(FileManager::file().getFileInfo().fileName());
    Mp3Tags tags = readMp3Tags(FileManager::file().getFileName());
    if (tags.valid) {
        ui->titleLineEdit->setText(tags.title);
        ui->artistLineEdit->setText(tags.artist);
        ui->albumLineEdit->setText(tags.album);
        ui->genreLineEdit->setText(tags.genre);
        ui->yearSpinBox->setValue(tags.year);
        ui->trackSpinBox->setValue(tags.track);
        ui->commentLineEdit->setText(tags.comment);
        if (!tags.cover.isNull()) {
            FileManager::file().storeCover(tags.cover);
            ui->coverLabel->setPixmap(FileManager::file().getCoverPixmap().scaled(ui->coverLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
            ui->deleteCoverButton->setEnabled(true);
        } else {
            FileManager::file().storeCover(QPixmap());
            ui->coverLabel->setText("Обложка не задана");
        }
        tags.cover = FileManager::file().getCoverPixmap();
        *originalTags = tags;
        FileManager::file().isChanged = false;
        ui->saveFileAction->setEnabled(false);
        ui->playAction->setEnabled(true);
        ui->stopAction->setEnabled(true);
    }
    player->setSource(QUrl::fromLocalFile(FileManager::file().getFileName()));
}

void MainWindow::on_openFileAction_triggered()
{
    if (FileManager::file().isChanged) {
        Reply reply = saveChangesQuestionMessage("Сохранить изменения?", "Хотите сохранить изменения, внесенные в этот файл?");
        if (reply == Yes) {
            on_saveFileAction_triggered();
        } else if (reply == Cancel) {
            return;
        }
    }
    if (FileManager::file().open()) {
        ui->openCoverButton->setEnabled(true);
        ui->fileLineEdit->setText(FileManager::file().getFileInfo().fileName());
        Mp3Tags tags = readMp3Tags(FileManager::file().getFileName());
        if (tags.valid) {
            ui->titleLineEdit->setText(tags.title);
            ui->artistLineEdit->setText(tags.artist);
            ui->albumLineEdit->setText(tags.album);
            ui->genreLineEdit->setText(tags.genre);
            ui->yearSpinBox->setValue(tags.year);
            ui->trackSpinBox->setValue(tags.track);
            ui->commentLineEdit->setText(tags.comment);
            if (!tags.cover.isNull()) {
                FileManager::file().storeCover(tags.cover);
                ui->coverLabel->setPixmap(FileManager::file().getCoverPixmap().scaled(ui->coverLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
                ui->deleteCoverButton->setEnabled(true);
            } else {
                FileManager::file().storeCover(QPixmap());
                ui->coverLabel->setText("Обложка не задана");
            }
            tags.cover = FileManager::file().getCoverPixmap();
            *originalTags = tags;
            FileManager::file().isChanged = false;
            ui->saveFileAction->setEnabled(false);
            ui->playAction->setEnabled(true);
            ui->stopAction->setEnabled(true);
        }
        player->setSource(QUrl::fromLocalFile(FileManager::file().getFileName()));
    }
}

void MainWindow::on_saveFileAction_triggered()
{
    Mp3Tags tags = saveTags();
    if (FileManager::file().canSave()) {
        saveMp3Tags(FileManager::file().getFileName(), tags);
        ui->saveFileAction->setEnabled(false);
        *originalTags = tags;
    }
}


void MainWindow::on_openCoverButton_clicked()
{
    if (FileManager::file().openCover()) {
        if (!FileManager::file().getCoverPixmap().isNull()) {
            ui->coverLabel->setPixmap(FileManager::file().getCoverPixmap().scaled(ui->coverLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
            ui->deleteCoverButton->setEnabled(true);
        }
        checkIfTagsChanged();
    }
}


void MainWindow::on_deleteCoverButton_clicked()
{
    FileManager::file().deleteCover();
    ui->coverLabel->setText("Обложка не задана");
    ui->deleteCoverButton->setEnabled(false);
    checkIfTagsChanged();
}


void MainWindow::on_saveNewFileAction_triggered()
{
    if (FileManager::file().saveNew()) {
        Mp3Tags tags = saveTags();
        saveMp3Tags(FileManager::file().getNewFileName(), tags);
    }
}

void MainWindow::onPlayerDurationChanged(qint64 duration) {
    int totalTime = static_cast<int>(qMin<qint64>(duration, std::numeric_limits<int>::max()));
    ui->seekSlider->setRange(0, totalTime);
    ui->totalTimeLabel->setText(formatTime(duration));
}

void MainWindow::onPlayerPositionChanged(qint64 position) {
    if (!seekSliderPressed) {
        int value = static_cast<int>(position);
        if (ui->seekSlider->maximum() >= value) {
            ui->seekSlider->setValue(value);
        }
        ui->currentTimeLabel->setText(formatTime(position));
    }
}

void MainWindow::on_volumeSlider_valueChanged(int value)
{
    player->onVolumeChanged(value);
    ui->volumeLabel->setText((QString::number(ui->volumeSlider->value())));
}

void MainWindow::on_volumeUpAction_triggered()
{
    int value = qBound(0, ui->volumeSlider->value() + 5, 100);
    if (value != ui->volumeSlider->value()) {
        ui->volumeSlider->setValue(value);
    }
}


void MainWindow::on_volumeDownAction_triggered()
{
    int value = qBound(0, ui->volumeSlider->value() - 5, 100);
    if (value != ui->volumeSlider->value()) {
        ui->volumeSlider->setValue(value);
    }
}


void MainWindow::on_playAction_triggered()
{
    if (player->playPause()) {
        ui->playButton->setText("▶");
        ui->playAction->setText("Воспроизвести");
    } else {
        ui->playButton->setText("||");
        ui->playAction->setText("Пауза");
    }
}


void MainWindow::on_stopAction_triggered()
{
    player->stop();
    ui->playButton->setText("▶");
    ui->playAction->setText("Воспроизвести");
}


void MainWindow::on_seekSlider_sliderPressed()
{
    seekSliderPressed = true;
}


void MainWindow::on_seekSlider_sliderReleased()
{
    seekSliderPressed = false;
    player->setPosition(qint64(ui->seekSlider->value()));
}


void MainWindow::on_seekSlider_sliderMoved(int position)
{
    ui->currentTimeLabel->setText(formatTime(qint64(position)));
}


void MainWindow::on_fastForwardAction_triggered()
{
    player->fastForward();
}


void MainWindow::on_rewindAction_triggered()
{
    player->rewind();
}


void MainWindow::on_minimizeAction_triggered()
{
    this->showMinimized();
}

void MainWindow::on_resetAction_triggered()
{
    ui->titleLineEdit->setText(originalTags->title);
    ui->artistLineEdit->setText(originalTags->artist);
    ui->albumLineEdit->setText(originalTags->album);
    ui->genreLineEdit->setText(originalTags->genre);
    ui->yearSpinBox->setValue(originalTags->year);
    ui->trackSpinBox->setValue(originalTags->track);
    ui->commentLineEdit->setText(originalTags->comment);
    if (!originalTags->cover.isNull()) {
        ui->coverLabel->setPixmap(originalTags->cover.scaled(ui->coverLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        ui->deleteCoverButton->setEnabled(true);
    } else {
        ui->coverLabel->setText("Обложка не задана");
        ui->deleteCoverButton->setEnabled(false);
    }
    FileManager::file().isChanged = false;
    ui->saveFileAction->setEnabled(false);
}


void MainWindow::on_fullScreenAction_triggered()
{
    if (this->isFullScreen()) {
        this->showNormal();
    } else {
        this->showFullScreen();
    }
}

