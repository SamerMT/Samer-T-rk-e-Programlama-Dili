#include "samer.h"
#include "lexer.h"
#include "interpreter.h"
#include <iostream>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include "highlighter.h"

samer::samer(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    QFont font("Consolas", 12);
    ui.codeEditor->setFont(font);
    ui.outputBox->setFont(font);

    qApp->setStyleSheet(
        "QMainWindow { background-color: #1e1e1e; }"
        "QPlainTextEdit {"
        "   background-color: #1e1e1e;"
        "   color: #d4d4d4;"
        "   selection-background-color: #264f78;"
        "}"
        "QTextEdit {"
        "   background-color: #1e1e1e;"
        "   color: #d4d4d4;"
        "}"
        "QMenuBar {"
        "   background-color: #2d2d2d;"
        "   color: #d4d4d4;"
        "}"
        "QMenu {"
        "   background-color: #2d2d2d;"
        "   color: #d4d4d4;"
        "}"
        "QPushButton {"
        "   background-color: #3c3c3c;"
        "   color: #d4d4d4;"
        "   border: 1px solid #555;"
        "   padding: 4px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #505050;"
        "}"
    );

    new Highlighter(ui.codeEditor->document());

    connect(ui.clearButton, &QPushButton::clicked, this, &samer::clearOutput);
    connect(ui.runButton, &QPushButton::clicked, this, &samer::runCode);
    connect(ui.actionOpen, &QPushButton::clicked, this, &samer::openFile);
    connect(ui.actionSave, &QPushButton::clicked, this, &samer::saveFile);
    connect(ui.action_Open, &QAction::triggered, this, &samer::openFile);
    connect(ui.action_Save, &QAction::triggered, this, &samer::saveFile);
    connect(ui.actionRun, &QAction::triggered, this, &samer::runCode);

 
}
void samer::runCode()
{


    QString input = ui.codeEditor->toPlainText();

    Lexer lexer(input.toStdString());
    auto tokens = lexer.tokenize();




    Interpreter interpreter(tokens);
    std::string result = interpreter.execute();

    ui.outputBox->clear();
    ui.outputBox->setText(QString::fromStdString(result));
}

samer::~samer()
{}


void samer::openFile()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Open File", "", "TurkLang Files (*.mtpp);;All Files (*)");

    if (fileName.isEmpty())
        return;

    QFile file(fileName);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream in(&file);
        ui.codeEditor->setPlainText(in.readAll());
        file.close();
    }
}

void samer::saveFile()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Save File", "", "TurkLang Files (*.mtpp);;All Files (*)");

    if (fileName.isEmpty())
        return;

    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&file);
        out << ui.codeEditor->toPlainText();
        file.close();
    }
}

void samer::clearOutput()
{
    ui.outputBox->clear();
}

