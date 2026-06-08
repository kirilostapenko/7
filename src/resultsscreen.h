#pragma once

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class ResultsScreen; }
QT_END_NAMESPACE

class ResultsScreen : public QWidget
{
    Q_OBJECT

public:
    explicit ResultsScreen(QWidget *parent = nullptr);
    ~ResultsScreen();

    void setResults(const QString &time, const QString &speed, const QString &accuracy);

signals:
    void restartTraining();
    void returnToMain();

private:
    Ui::ResultsScreen *ui;
};
