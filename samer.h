
#include <QtWidgets/QMainWindow>
#include "ui_samer.h"

class samer : public QMainWindow
{
    Q_OBJECT

public:
    samer(QWidget *parent = nullptr);
    ~samer();

private:
    Ui::samer ui;

private slots:
    void runCode();
    void clearOutput();

private slots:
    void openFile();
    void saveFile();
};

