#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "startscreen.h"
#include "trainingscreen.h"
#include "resultsscreen.h"

#include <QVBoxLayout>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Create screens
    m_startScreen    = new StartScreen(this);
    m_trainingScreen = new TrainingScreen(this);
    m_resultsScreen  = new ResultsScreen(this);

    // Insert into stacked widget pages
    QVBoxLayout *startLayout = new QVBoxLayout(ui->pageStart);
    startLayout->setContentsMargins(0,0,0,0);
    startLayout->addWidget(m_startScreen);

    QVBoxLayout *trainingLayout = new QVBoxLayout(ui->pageTraining);
    trainingLayout->setContentsMargins(0,0,0,0);
    trainingLayout->addWidget(m_trainingScreen);

    QVBoxLayout *resultsLayout = new QVBoxLayout(ui->pageResults);
    resultsLayout->setContentsMargins(0,0,0,0);
    resultsLayout->addWidget(m_resultsScreen);

    // Navigation connections
    connect(m_startScreen,    &StartScreen::startTraining,      this, &MainWindow::onStartTraining);
    connect(m_trainingScreen, &TrainingScreen::trainingFinished, this, &MainWindow::onRestartTraining);
    connect(m_resultsScreen,  &ResultsScreen::restartTraining,  this, &MainWindow::onRestartTraining);
    connect(m_resultsScreen,  &ResultsScreen::returnToMain,     this, &MainWindow::onReturnToMain);

    // Menu
    connect(ui->actionExit,  &QAction::triggered, this, &QWidget::close);
    connect(ui->actionAbout, &QAction::triggered, this, &MainWindow::onAbout);

    ui->stackedWidget->setCurrentIndex(PAGE_START);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onStartTraining()
{
    ui->stackedWidget->setCurrentIndex(PAGE_TRAINING);
    m_trainingScreen->setFocus();
}

void MainWindow::onRestartTraining()
{
    ui->stackedWidget->setCurrentIndex(PAGE_TRAINING);
    m_trainingScreen->setFocus();
}

void MainWindow::onReturnToMain()
{
    ui->stackedWidget->setCurrentIndex(PAGE_START);
}

void MainWindow::onAbout()
{
    QMessageBox::about(this, "About TypingTrainer",
        "TypingTrainer\n\nA keyboard typing speed trainer built with Qt Widgets.");
}
