#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "drawingwidget.h"

#include <QVBoxLayout>
#include <QFrame>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout* layout = new QVBoxLayout(central);

    frame = new QFrame(central);
    frame->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    frame->setStyleSheet("background-color:white");

    layout->addWidget(frame);

    drawnWidget = new drawingWidget(frame);
    drawnWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QVBoxLayout* frameLayout = new QVBoxLayout(frame);
    frameLayout->setContentsMargins(0, 0, 0, 0);
    frameLayout->addWidget(drawnWidget);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::moveEvent(QMoveEvent* event){
    QMainWindow::moveEvent(event);
    rectFrame = frame->geometry();
}


