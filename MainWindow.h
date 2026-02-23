
// MainWindow.h
// The main application window  holds all the UI panels



#include <QMainWindow>
#include <QPlainTextEdit>   // code editor
#include <QTextEdit>        // debug log
#include <QPushButton>      // Build / Run buttons
#include <QLabel>
#include <QProcess>         // runs the external compiler
#include <QTimer>           // drives the simulation loop

class SimulatorWidget;      // forward declaration (defined below)

class MainWindow : public QMainWindow
{
    Q_OBJECT   // needed for signals/slots to work

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    // Called when user clicks "Build"
    void onBuild();

    // Called when user clicks "Run"
    void onRun();

    // Called when arduino-cli finishes
    void onCompileDone(int exitCode);

    // Called every tick of the simulation timer
    void onSimTick();

private:
    //  UI widgets 
    QPlainTextEdit  *m_editor;      // where user types Arduino code
    QTextEdit       *m_log;         // shows compiler output & debug info
    QPushButton     *m_buildBtn;
    QPushButton     *m_runBtn;
    SimulatorWidget *m_simulator;   // draws LEDs and the Arduino board

    //  Backend objects 
    QProcess *m_compiler;           // external arduino-cli process
    QTimer   *m_simTimer;           // fires every 500 ms during simulation
    bool      m_compiled = false;   // true only after a successful build

    //  Helpers 
    void setupLayout();
    void log(const QString &msg);   // append a message to the debug panel
};
