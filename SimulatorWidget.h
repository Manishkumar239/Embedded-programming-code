
// SimulatorWidget.h
// Draws the Arduino board + LEDs on screen



#include <QWidget>
#include <QMap>

class SimulatorWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SimulatorWidget(QWidget *parent = nullptr);

    // Flip a pin between HIGH and LOW (used by the sim timer)
    void togglePin(int pin);

    // Set a pin to a specific state (true = HIGH = LED on)
    void setPinState(int pin, bool high);

protected:
    // Qt calls this automatically whenever the widget needs redrawing
    void paintEvent(QPaintEvent *event) override;

private:
    // Stores whether each pin is HIGH (true) or LOW (false)
    QMap<int, bool> m_pinState;
};
