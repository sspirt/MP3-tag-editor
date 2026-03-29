#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "./ui_mainwindow.h"
#include "tagreader.h"
#include "mediaplayer.h"
#include <QCloseEvent>
#include <QMainWindow>
#include <QDate>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QKeyEvent>
#include <QWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void openMainWindow();

private slots:
    void checkIfTagsChanged();
    void onPlayerDurationChanged(qint64 duration);
    void onPlayerPositionChanged(qint64 position);
    Mp3Tags saveTags();
    void on_openFileAction_triggered();
    void on_saveFileAction_triggered();
    void on_openCoverButton_clicked();
    void on_deleteCoverButton_clicked();
    void on_saveNewFileAction_triggered();
    void on_volumeSlider_valueChanged(int value);
    void on_volumeUpAction_triggered();
    void on_volumeDownAction_triggered();
    void on_playAction_triggered();
    void on_stopAction_triggered();
    void on_seekSlider_sliderPressed();
    QString formatTime(qint64 ms);
    void on_seekSlider_sliderReleased();
    void on_seekSlider_sliderMoved(int position);
    void on_fastForwardAction_triggered();
    void on_rewindAction_triggered();
    void on_minimizeAction_triggered();
    void on_resetAction_triggered();

    void on_fullScreenAction_triggered();

private:
    Ui::MainWindow *ui;
    Player *player;
    bool seekSliderPressed = false;

protected:
    void closeEvent(QCloseEvent *event) override;
};
#endif // MAINWINDOW_H
