#include "drawingwidget.h"
#include <QPainter>
#include <QPen>

drawingWidget::drawingWidget(QWidget *parent)
    : QWidget{parent}
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    //m_frameRect = this->parentWidget()->geometry();
}

void drawingWidget::setFrameRect(const QRect &rect)
{
    m_frameRect = rect;
    update();
}

void drawingWidget::setColor(const QColor &color)
{
    m_color = color;
    update();
}

void drawingWidget::setLineWidth(int width)
{
    m_lineWidth = width;
    update();
}



void drawingWidget::drawRuleOfThirds(QPainter &p)
{
    int w = width();
    int h = height();

    p.drawLine(w / 3, 0, w / 3, h);
    p.drawLine(2 * w / 3, 0, 2 * w / 3, h);

    p.drawLine(0, h / 3, w, h / 3);
    p.drawLine(0, 2 * h / 3, w, 2 * h / 3);
}

void drawArc90(QPainter &painter, QPointF C, QPointF P1, QPointF P2) {
    double r = QLineF(C, P1).length();

    QRectF rect(C.x() - r, C.y() - r, 2*r, 2*r);

    double angleStart = qRadiansToDegrees(qAtan2(-(P1.y() - C.y()), P1.x() - C.x()));
    if(angleStart < 0) angleStart += 360;

    int startAngle = static_cast<int>(angleStart * 16);

    double angleEnd = qRadiansToDegrees(qAtan2(-(P2.y() - C.y()), P2.x() - C.x()));
    if(angleEnd < 0) angleEnd += 360;

    double diff = angleEnd - angleStart;

    int spanAngle;
    if(diff > 0 && diff <= 180) {
        spanAngle = 90 * 16;
    } else if(diff < 0 && diff >= -180) {
        spanAngle = -90 * 16;
    } else if(diff > 180) {
        spanAngle = -90 * 16;
    } else {
        spanAngle = 90 * 16;
    }

    painter.drawArc(rect, startAngle, spanAngle);
}

void drawNCarresArcs(QPainter &p, int n, int w, int h) {
    double phi = 0.618;
    double size = h;
    double x = 0;
    double y = 0;

    for(int i = 0; i < n; ++i) {
        QPointF C, P1, P2;

        switch(i % 4) {
        case 0:
            C  = QPointF(x + size, y + size);
            P1 = QPointF(x, y + size);
            P2 = QPointF(x + size, y);
            x += size;
            break;
        case 1:
            C  = QPointF(x, y + size);
            P1 = QPointF(x, y);
            P2 = QPointF(x + size, y + size);
            y += size;
            break;
        case 2:
            C  = QPointF(x, y);
            P1 = QPointF(x + size, y);
            P2 = QPointF(x, y + size);
            x -= size * phi;
            break;
        case 3:
            C  = QPointF(x + size, y);
            P1 = QPointF(x + size, y + size);
            P2 = QPointF(x, y);
            y -= size * phi;
            break;
        }

        drawArc90(p, C, P1, P2);
        size *= phi;
        if(size < 1) break;
    }
}

void drawingWidget::drawGoldenSpiral(QPainter &p)
{
    int w = width();
    int h = height();

    // QPoint arc1pc = QPoint(h, h);
    // QPoint arc1p1 = QPoint(0, h);
    // QPoint arc1p2 = QPoint(h, 0);

    // drawArc90(p, arc1pc, arc1p1, arc1p2);

    // QPoint arc2pc = QPoint(w-h, w-h);
    // QPoint arc2p1 = QPoint(w-h, 0);
    // QPoint arc2p2 = QPoint(w, w-h);

    // drawArc90(p, arc2pc, arc2p1, arc2p2);

    // QPoint arc3pc = QPoint(w-(h-(w-h)), h-(w-h));
    // QPoint arc3p1 = QPoint(w, w-h);
    // QPoint arc3p2 = QPoint((w-(h-(w-h))), h);

    // drawArc90(p, arc3pc, arc3p1, arc3p2);

    int size1 = h;
    QPoint arc1pc(size1, size1);
    QPoint arc1p1(0, size1);
    QPoint arc1p2(size1, 0);
    qDebug() << "Arc1:" << "Center:" << arc1pc << "P1:" << arc1p1 << "P2:" << arc1p2;
    drawArc90(p, arc1pc, arc1p1, arc1p2);

    int size2 = w - h;
    QPoint arc2pc(0, size1);
    QPoint arc2p1(0, size1);
    QPoint arc2p2(size2, 0);
    qDebug() << "Arc2:" << "Center:" << arc2pc << "P1:" << arc2p1 << "P2:" << arc2p2;
    drawArc90(p, arc2pc, arc2p1, arc2p2);

    int size3 = 2*h - w;
    QPoint arc3pc(w - size3, 0);
    QPoint arc3p1(w - size3, size3);
    QPoint arc3p2(w, 0);
    qDebug() << "Arc3:" << "Center:" << arc3pc << "P1:" << arc3p1 << "P2:" << arc3p2;
    drawArc90(p, arc3pc, arc3p1, arc3p2);

    // int n = 5;
    // drawNCarresArcs(p, n, w, h);


}


void drawingWidget::paintEvent(QPaintEvent *)
{

    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QPen pen(m_color, m_lineWidth);
    p.setPen(pen);

    //p.translate(m_frameRect.topLeft());

    //drawRuleOfThirds(p);
    setColor(Qt::red);
    //drawGoldenSpiral(p);

    //setColor(Qt::blue);
    drawNCarresArcs(p, 3, width(), height());

}