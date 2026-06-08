#include "startscreen.h"
#include "ui_startscreen.h"

StartScreen::StartScreen(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::StartScreen)
{
    ui->setupUi(this);

    // Populate with placeholder lessons (will be replaced in PR8)
    ui->comboLesson->addItem("Starter Text");
    ui->comboLesson->addItem("Numbers and Symbols");
    ui->comboLesson->addItem("Common Words Part 1");
    ui->comboLesson->addItem("Common Words Part 2");
    ui->comboLesson->addItem("Python Code Sample");
    ui->comboLesson->addItem("Lorem Ipsum");

    connect(ui->btnStartTraining, &QPushButton::clicked, this, &StartScreen::onStartClicked);
}

StartScreen::~StartScreen()
{
    delete ui;
}

void StartScreen::onStartClicked()
{
    emit startTraining();
}
