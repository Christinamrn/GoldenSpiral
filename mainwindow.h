#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "drawingwidget.h"

#include <QMainWindow>
#include <QFrame>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    QRect rectFrame;

protected:
    void moveEvent(QMoveEvent* event);

private:
    Ui::MainWindow *ui;

    QFrame* frame = nullptr;
    drawingWidget* drawnWidget = nullptr;
};
#endif // MAINWINDOW_H
