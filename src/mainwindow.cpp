#include "mainwindow.h"
#include "../ui_mainwindow.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent): QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //disable resizing window
    setWindowFlags(Qt::MSWindowsFixedSizeDialogHint);
    setFixedSize(width(), height());
    this->setWindowTitle("WAVe");
    watcher.addPath("./music");
    p.q.fillQueue("./music");

    updateList();

    updatePlayButton();

    ui->volumeSlider->setRange(0, 100);
    ui->volumeSlider->setValue(100);

    connect(ui->PlayBtn, &QPushButton::clicked, this, &MainWindow::handlePlayButtonPush);
    connect(ui->NextBtn, &QPushButton::clicked, this, &MainWindow::handleNextButtonPush);
    connect(ui->PrevBtn, &QPushButton::clicked, this, &MainWindow::handlePrevButtonPush);
    connect(ui->repeatBtn, &QPushButton::clicked, this, &MainWindow::hanleRepeatleButtonPush);
    connect(ui->shuffleBtn, &QPushButton::clicked, this, &MainWindow::hanleShuffleButtonPush);

    connect(&watcher, &QFileSystemWatcher::directoryChanged, this, &MainWindow::updateQueue);

    connect(ui->audioSlider, &QSlider::sliderMoved, this, [this](int val){
        p.get_slider_position(val);
    });
    connect(ui->audioSlider, &QSlider::sliderReleased, this, [this](){
        p.play();
    });

    connect(ui->volumeSlider, &QSlider::valueChanged, this, [this](int val){
        p.set_volume(val);
    });

    connect(ui->listWidget, &QListWidget::itemClicked, this, [this](QListWidgetItem *item) {
        int index = ui->listWidget->row(item);
        //p.set_mode(MODE::LIST);
        p.q.setCurrentTrack(index);
        setTrack(0);
    });
    connect(&p, &Core::Player::currentTime, this, &MainWindow::onTimeChanged);
    connect(&p, &Core::Player::currentProgress, this, &MainWindow::onProgressChanged);
    connect(&p, &Core::Player::trackEnded, this, &MainWindow::setNextTrack);

    ui->frame->setFrameShape(QFrame::NoFrame); //делает фрейм прозрачным
    connect(ui->trackListBtn, &QPushButton::clicked, this, [this](){
        if(trackList)
        {
            ui->listWidget->hide();
            trackList = !trackList;
            ui->frame->move(170, 20);
        }
        else{
            ui->listWidget->show();
            trackList = !trackList;
            ui->frame->move(300, 20);
        }
    });
}

MainWindow::~MainWindow()
{
    //p.~Player();
    delete ui;
}

void MainWindow::updateList()
{ 
    ui->listWidget->clear();
    ui->listWidget->setIconSize(QSize(32,32));

    for(const auto& track : p.q.track_queue) {

        QListWidgetItem *item;

        if(!track.apic.empty())
        {
            QByteArray byteArray(reinterpret_cast<const char*>(track.apic.data()), track.apic.length());
            QImage img;
            img.loadFromData(byteArray);
            QPixmap pixmap = QPixmap::fromImage(img);
            pixmap = pixmap.scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            item = new QListWidgetItem(pixmap, QString::fromStdString(track.track_name));
        }
        else{
            item = new QListWidgetItem(QIcon(":/default_cover.png"), QString::fromStdString(track.track_name));
        }

        ui->listWidget->addItem(item);
    }
}


void MainWindow::setTrack(const int& position)
{

    try{
        if(p.get_current_mode() == Core::MODE::SHUFFLE){
            p.setTrack(p.q.setRandomTrack());
        }
        else{
            p.setTrack(position);
        }
    }
    catch(const std::runtime_error& e)
    {
        p.set_current_state(Core::PlayerState::STOPPED);
        //showMessage(static_cast<std::string>(e.what()));
        //return;
        p.setTrack(position + 1);
    }

    const Track* t = p.q.getCurrentTrack();
    ui->trackName->setText(QString::fromStdString(t->track_name));
    ui->trackArtist->setText(QString::fromStdString(t->track_artist));
    ui->audioSlider->setRange(0, 100);

    ui->total_time->setText(QString::fromStdString(p.count_total_time()));

    //std::string apic = p.q.getCurrentTrackApic();
    if(!t->apic.empty())
    {
        QByteArray byteArray(reinterpret_cast<const char*>(t->apic.data()), t->apic.length());
        QImage img;
        img.loadFromData(byteArray);
        QPixmap pixmap = QPixmap::fromImage(img);
        ui->label->setPixmap(pixmap);
    }
    else{
        ui->label->setPixmap(QPixmap(":/vynil2.jpeg"));
    }

    p.play();
    updatePlayButton();
}

void MainWindow::showMessage(const std::string& msg)
{
    QMessageBox m;
    m.setText(QString::fromStdString(msg));
    m.exec();
}

void MainWindow::updatePlayButton()
{
    switch (p.get_current_state())
    {
    case Core::PlayerState::PLAYING:
        ui->PlayBtn->setIcon(
            style()->standardIcon(QStyle::SP_MediaPause)
            );
        break;
    case Core::PlayerState::STOPPED:
        ui->PlayBtn->setIcon(
            style()->standardIcon(QStyle::SP_MediaPlay)
            );
        break;
    case Core::PlayerState::PAUSED:
        ui->PlayBtn->setIcon(
            style()->standardIcon(QStyle::SP_MediaPlay)
            );
        break;
    }
}

void MainWindow::onTimeChanged(const std::string& current_time)
{
    ui->played_time->setText(QString::fromStdString(p.count_current_time()));
}

void MainWindow::onProgressChanged(u32 currentBytes, u32 totalBytes)
{
    // защита от авто-триггера seek
    ui->audioSlider->blockSignals(true);

    ui->audioSlider->setRange(0, totalBytes);
    ui->audioSlider->setValue(currentBytes);

    ui->audioSlider->blockSignals(false);
}

/**
 * @todo ПЕРЕДЕЛАТЬ
 */
void MainWindow::handlePlayButtonPush()//ПЕРЕДЕЛАТЬ
{
    if(p.get_current_state() == Core::PlayerState::STOPPED)
    {
        setTrack(0);
    }
    else if(p.get_current_state() == Core::PlayerState::PAUSED)
    {
        p.play();
    }
    else if(p.get_current_state() == Core::PlayerState::PLAYING)
    {
        p.pause();
    }
    updatePlayButton();
}

void MainWindow::handlePrevButtonPush()
{
    p.pause();
    //p.set_mode(MODE::LIST);
    setTrack(-1);

    QListWidgetItem* item = ui->listWidget->item(p.q.currentIndex());
    ui->listWidget->setCurrentItem(item);
}

void MainWindow::handleNextButtonPush()
{
    p.pause();
    //p.set_mode(MODE::LIST);
    setTrack(1);

    QListWidgetItem* item = ui->listWidget->item(p.q.currentIndex());
    ui->listWidget->setCurrentItem(item);
}
void MainWindow::hanleRepeatleButtonPush()
{
    p.set_mode(Core::MODE::REPEAT);
    if(p.get_current_mode() == Core::MODE::REPEAT)
    {
        ui->repeatBtn->setStyleSheet("background-color: #0b77cf");
        ui->shuffleBtn->setStyleSheet("background-color: #4b4b4b");
    }
    else{
        ui->repeatBtn->setStyleSheet("background-color: #4b4b4b");
    }
}

void MainWindow::hanleShuffleButtonPush()
{
    p.set_mode(Core::MODE::SHUFFLE);
    if(p.get_current_mode() == Core::MODE::SHUFFLE)
    {
        ui->shuffleBtn->setStyleSheet("background-color: #0b77cf");
        ui->repeatBtn->setStyleSheet("background-color: #4b4b4b");
    }
    else{
        ui->shuffleBtn->setStyleSheet("background-color: #4b4b4b");
    }
}

void MainWindow::setNextTrack()
{
    if(p.get_current_mode() == Core::MODE::REPEAT)
    {
        p.repeat();
    }
    else{
        setTrack(1);
    }

    QListWidgetItem* item = ui->listWidget->item(p.q.currentIndex());
    ui->listWidget->setCurrentItem(item);
}

void MainWindow::updateQueue()
{
    p.q.fillQueue();
    updateList();
}
