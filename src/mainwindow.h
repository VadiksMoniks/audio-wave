#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "Core/Player.hpp"
#include <QMainWindow>
#include "Common/types.h"
#include <QFileSystemWatcher>

/**
*@todo СДЕЛАТЬ ВЫБОР ДИРЕКТОРИИ С ПЕСНЯМИ И КАК-ТО ПОФИКСИТЬ МОМЕНТ, ЕСЛИ ПАПКА НЕ СОДЕРЖИТ ТРЕКОВ, ТОЖЕ СООБЩЕНИЕ КИДАТЬ
*@todo REPEAT ?SHUFFLE?
*/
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
    void updateList();
    //void audioLoop();
    void setTrack(const int& position);
    void initSlider();
    void pause();
    void showMessage(const std::string& msg);
    void updatePlayButton();

private:
    Ui::MainWindow *ui;

    Core::Player p;
    QFileSystemWatcher watcher;
    bool trackList = true;

private slots:
    void handlePlayButtonPush();
    void handlePrevButtonPush();
    void handleNextButtonPush();
    void hanleRepeatleButtonPush();
    void hanleShuffleButtonPush();
    void onTimeChanged(const std::string& current_time);
    void onProgressChanged(u32 currentBytes, u32 totalBytes);
    void setNextTrack();
    void updateQueue();//rename to update list mb or sthg like that
};
#endif // MAINWINDOW_H
