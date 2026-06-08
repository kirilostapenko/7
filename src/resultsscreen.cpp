#include "resultsscreen.h"
#include "ui_resultsscreen.h"

ResultsScreen::ResultsScreen(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ResultsScreen)
{
    ui->setupUi(this);

    connect(ui->btnRestart, &QPushButton::clicked, this, &ResultsScreen::restartTraining);
    connect(ui->btnReturn,  &QPushButton::clicked, this, &ResultsScreen::returnToMain);
}

ResultsScreen::~ResultsScreen()
{
    delete ui;
}

void ResultsScreen::setResults(const QString &time, const QString &speed, const QString &accuracy)
{
    ui->labelTimeValue->setText(time);
    ui->labelSpeedValue->setText(speed);
    ui->labelAccuracyValue->setText(accuracy);
}
