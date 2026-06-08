#pragma once

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class StartScreen; }
QT_END_NAMESPACE

class StartScreen : public QWidget
{
    Q_OBJECT

public:
    explicit StartScreen(QWidget *parent = nullptr);
    ~StartScreen();

signals:
    void startTraining();

private slots:
    void onStartClicked();

private:
    Ui::StartScreen *ui;
};
