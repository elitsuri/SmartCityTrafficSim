#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_SmartCityTrafficSim.h"

class SmartCityTrafficSim : public QMainWindow
{
    Q_OBJECT

public:
    SmartCityTrafficSim(QWidget *parent = nullptr);
    ~SmartCityTrafficSim();

private:
    Ui::SmartCityTrafficSimClass ui;
};

