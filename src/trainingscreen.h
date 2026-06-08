#pragma once

#include <QWidget>
#include "lessonmodel.h"

QT_BEGIN_NAMESPACE
namespace Ui { class TrainingScreen; }
QT_END_NAMESPACE

class TrainingScreen : public QWidget
{
    Q_OBJECT

public:
    explicit TrainingScreen(QWidget *parent = nullptr);
    ~TrainingScreen();

    void setLesson(const QString &text);
    void resetSession();

    LessonModel *model() { return &m_model; }

signals:
    void trainingFinished();

private slots:
    void onAdvanceClicked(); // temporary test action

private:
    Ui::TrainingScreen *ui;
    LessonModel m_model;

    void buildKeyboard();
    void updateDisplay();
};
