#pragma once

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class StartScreen;
class TrainingScreen;
class ResultsScreen;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStartTraining();
    void onRestartTraining();
    void onReturnToMain();
    void onAbout();

private:
    Ui::MainWindow *ui;
    StartScreen    *m_startScreen;
    TrainingScreen *m_trainingScreen;
    ResultsScreen  *m_resultsScreen;

    static constexpr int PAGE_START    = 0;
    static constexpr int PAGE_TRAINING = 1;
    static constexpr int PAGE_RESULTS  = 2;
};
