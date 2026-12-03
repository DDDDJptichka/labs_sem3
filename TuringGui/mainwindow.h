#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "TuringMachine.hpp"

class MainWindow : public QMainWindow{

private:

    TuringMachine tm;

public:

    explicit MainWindow(QWidget* parent = nullptr);

};

#endif