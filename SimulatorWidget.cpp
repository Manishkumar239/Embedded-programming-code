
// SimulatorWidget.cpp

#include "SimulatorWidget.h"
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QFont>

SimulatorWidget::SimulatorWidget(QWidget *parent) : QWidget(parent)
{
    setMinimumSize(400, 400);
    // All pins start LOW (off)
}

//  Toggle a pin between HIGH and LOW 
void SimulatorWidget::togglePin(int pin)
{
    // If pin not in map yet, it defaults to false (LOW)
    m_pinState[pin] = !m_pinState.value(pin, false);
    update();   // ask Qt to repaint the widget
}

void SimulatorWidget::setPinState(int pin, bool high)
{
    m_pinState[pin] = high;
    update();
}

//  Draw everything 
// Qt calls this automatically when the widget needs redrawing
void SimulatorWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);  // smooth edges

    // Background 
    p.fillRect(rect(), QColor("#0f172a"));

    //  Arduino board (a green rectangle) 
    QRect board(40, 40, 160, 320);
    p.setPen(QPen(QColor("#22c55e"), 3));
    p.setBrush(QColor("#052e16"));
    p.drawRoundedRect(board, 8, 8);

    // Board label
    p.setPen(QColor("#4ade80"));
    p.setFont(QFont("Courier New", 10, QFont::Bold));
    p.drawText(55, 70, "Arduino Uno");

    // Draw pins D0-D13 on the right edge of the board 
    p.setFont(QFont("Courier New", 8));
    for (int i = 0; i <= 13; i++) {
        int pinX = board.right();          // right edge of board
        int pinY = board.top() + 80 + i * 17;

        // Pin connector dot (gold)
        p.setPen(Qt::NoPen);
        p.setBrush(QColor("#fbbf24"));
        p.drawEllipse(pinX - 5, pinY - 5, 10, 10);

        // Pin label
        p.setPen(QColor("#fbbf24"));
        p.drawText(pinX - 30, pinY + 4, QString("D%1").arg(i));
    }

    //  Draw an LED for pin 13 
    bool ledOn = m_pinState.value(13, false);   // is pin 13 HIGH?

    int ledX = 280, ledY = 180;                 // LED position on screen

    // Wire from pin 13 on board to LED
    int pin13Y = board.top() + 80 + 13 * 17;
    p.setPen(QPen(QColor(ledOn ? "#00ff88" : "#334155"), 1, Qt::DashLine));
    p.drawLine(board.right(), pin13Y, ledX, ledY);

    // LED circle bright green when ON, dark when OFF
    p.setPen(QPen(QColor(ledOn ? "#00ff88" : "#1e3a2a"), 2));
    p.setBrush(QColor(ledOn ? "#00ff88" : "#0f2a1a"));
    p.drawEllipse(ledX - 20, ledY - 20, 40, 40);

    // LED label
    p.setPen(QColor("#94a3b8"));
    p.setFont(QFont("Courier New", 9));
    p.drawText(ledX - 15, ledY + 35, "LED D13");

    // ON/OFF text inside the LED
    p.setPen(QColor(ledOn ? "#052e16" : "#334155"));
    p.setFont(QFont("Courier New", 7, QFont::Bold));
    p.drawText(ledX - 8, ledY + 4, ledOn ? "ON" : "OFF");
}
