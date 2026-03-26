#ifndef DRAWINGWIDGET_H
#define DRAWINGWIDGET_H

#include <QWidget>

class drawingWidget : public QWidget
{
    Q_OBJECT
public:
    explicit drawingWidget(QWidget *parent = nullptr);

    void setFrameRect(const QRect& rect);
    void setColor(const QColor& color);
    void setLineWidth(int width);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QRect m_frameRect;
    QColor m_color = QColor(Qt::red);
    int m_lineWidth = 2;

    void drawRuleOfThirds(QPainter &p);
    void drawGoldenSpiral(QPainter &p);

signals:
};

#endif // DRAWINGWIDGET_H
