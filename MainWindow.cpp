
// MainWindow.cpp

#include "MainWindow.h"
#include "SimulatorWidget.h"

#include <QSplitter>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QDateTime>

//  Constructor
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("Arduino Simulator");
    resize(1200, 700);

    // Create backend objects
    m_compiler = new QProcess(this);
    m_simTimer = new QTimer(this);
    m_simTimer->setInterval(500);   // simulation "tick" every 500 ms

    // Wire up signals → slots
    connect(m_compiler, QOverload<int,QProcess::ExitStatus>::of(&QProcess::finished),
            this, [this](int code){ onCompileDone(code); });

    connect(m_simTimer, &QTimer::timeout, this, &MainWindow::onSimTick);

    setupLayout();
    log("Ready. Write some Arduino code and press Build.");
}

// Build the UI layout 
void MainWindow::setupLayout()
{
    // Control bar (Build + Run buttons) 
    m_buildBtn = new QPushButton(" Build");
    m_runBtn   = new QPushButton(" Run");
    m_runBtn->setEnabled(false);   // disabled until build succeeds

    auto *controlBar = new QHBoxLayout;
    controlBar->addWidget(m_buildBtn);
    controlBar->addWidget(m_runBtn);
    controlBar->addStretch();

    // Code editor 
    m_editor = new QPlainTextEdit;
    m_editor->setFont(QFont("Courier New", 11));
    // Pre-fill with a simple blink example
    m_editor->setPlainText(
        "void setup() {\n"
        "  pinMode(13, OUTPUT);\n"
        "}\n\n"
        "void loop() {\n"
        "  digitalWrite(13, HIGH);  // LED on\n"
        "  delay(500);\n"
        "  digitalWrite(13, LOW);   // LED off\n"
        "  delay(500);\n"
        "}"
    );

    auto *editorBox = new QGroupBox("Arduino Code");
    auto *editorLayout = new QVBoxLayout(editorBox);
    editorLayout->addWidget(m_editor);

    // Debug log 
    m_log = new QTextEdit;
    m_log->setReadOnly(true);
    m_log->setFont(QFont("Courier New", 9));
    m_log->setMaximumHeight(140);

    auto *logBox = new QGroupBox("Debug / Compiler Output");
    auto *logLayout = new QVBoxLayout(logBox);
    logLayout->addWidget(m_log);

    // Left panel = controls + editor + log 
    auto *leftWidget = new QWidget;
    auto *leftLayout = new QVBoxLayout(leftWidget);
    leftLayout->addLayout(controlBar);
    leftLayout->addWidget(editorBox, 3);
    leftLayout->addWidget(logBox,    1);

    //  Simulator widget (right panel)
    m_simulator = new SimulatorWidget(this);
    auto *simBox = new QGroupBox("Simulator");
    auto *simLayout = new QVBoxLayout(simBox);
    simLayout->addWidget(m_simulator);

    // Splitter keeps both sides resizable 
    auto *splitter = new QSplitter(Qt::Horizontal);
    splitter->addWidget(leftWidget);
    splitter->addWidget(simBox);
    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 1);
    setCentralWidget(splitter);

    //  Connect buttons
    connect(m_buildBtn, &QPushButton::clicked, this, &MainWindow::onBuild);
    connect(m_runBtn,   &QPushButton::clicked, this, &MainWindow::onRun);
}

// SLOT: user clicked Build 
void MainWindow::onBuild()
{
    m_compiled = false;
    m_runBtn->setEnabled(false);
    m_simTimer->stop();

    // 1. Get the code from the editor
    QString code = m_editor->toPlainText();
    if (code.trimmed().isEmpty()) {
        log("ERROR: Editor is empty!"); return;
    }

    
    QString sketchDir  = QDir::tempPath() + "/MySketch";
    QString sketchFile = sketchDir + "/MySketch.ino";
    QDir().mkpath(sketchDir);

    QFile f(sketchFile);
    if (f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&f);
        out << code;
    }

    //  Run arduino-cli compile
    log("Building...");
    m_compiler->setProcessChannelMode(QProcess::MergedChannels);
    m_compiler->start("arduino-cli",
        {"compile", "--fqbn", "arduino:avr:uno", sketchDir});
}

//   compilation finished 
void MainWindow::onCompileDone(int exitCode)
{
    // Read all output from the compiler
    QString output = QString::fromUtf8(m_compiler->readAll());
    log(output);

    if (exitCode == 0) {
        // Success!
        m_compiled = true;
        m_runBtn->setEnabled(true);
        log("✓ Build successful! Press Run to simulate.");
    } else {
        log("✗ Build failed. Fix the errors above.");
    }
}

//  user clicked Run
void MainWindow::onRun()
{
    if (!m_compiled) {
        log("Please build first!"); return;
    }
    log("Simulation started...");
    m_simTimer->start();   // start ticking onSimTick fires every 500 ms
}

//  simulation tick (every 500 ms) 
void MainWindow::onSimTick()
{
    // Toggle the LED on pin 13 (simple blink simulation)
    m_simulator->togglePin(13);
}

// Helper: append a timestamped line to the debug log 
void MainWindow::log(const QString &msg)
{
    QString time = QDateTime::currentDateTime().toString("hh:mm:ss");
    m_log->append(QString("[%1] %2").arg(time, msg));
}
