#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "Core/Player.hpp"
#include <QMainWindow>
#include "Common/types.h"
#include <QFileSystemWatcher>
#include <QApplication>
#include <QKeyEvent>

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

protected:
    //void keyPressEvent(QKeyEvent *event) override;
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    void handlePlayButtonPush();
    void handlePrevButtonPush();
    void handleNextButtonPush();
    void onTimeChanged(const std::string& current_time);
    void onProgressChanged(u32 currentBytes, u32 totalBytes);
    void setNextTrack();
    void updateQueue();//rename to update list mb or sthg like that
};
#endif // MAINWINDOW_H
