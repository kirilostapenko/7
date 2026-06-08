#include "trainingscreen.h"
#include "ui_trainingscreen.h"

#include <QGridLayout>
#include <QPushButton>
#include <QFont>
#include <QMenu>
#include <QAction>

static const QList<QStringList> KEY_ROWS = {
    {"`","1","2","3","4","5","6","7","8","9","0","-","=","←"},
    {"Tab","Q","W","E","R","T","Y","U","I","O","P","[","]"},
    {"Caps","A","S","D","F","G","H","J","K","L",";","↵"},
    {"⇧","Z","X","C","V","B","N","M",",",".","/","⇧"},
    {"Ctrl","","Space","","Ctrl"}
};

TrainingScreen::TrainingScreen(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::TrainingScreen)
{
    ui->setupUi(this);

    ui->frameInfoBar->setStyleSheet("QFrame { background: #f0f0f0; border-bottom: 1px solid #ccc; }");
    ui->frameTextArea->setStyleSheet("QFrame { background: white; }");

    QFont textFont("Courier New", 14);
    ui->labelPrevLine->setFont(textFont);
    ui->labelCurrLine->setFont(textFont);
    ui->labelPrevLine->setStyleSheet("color: #999;");

    buildKeyboard();

    // Temporary "advance" button for testing without keyboard (PR7 requirement)
    QPushButton *btnAdvance = new QPushButton("→ Next char (test)", this);
    btnAdvance->setObjectName("btnAdvanceTest");
    // Insert before keyboard
    qobject_cast<QVBoxLayout*>(layout())->insertWidget(2, btnAdvance);
    connect(btnAdvance, &QPushButton::clicked, this, &TrainingScreen::onAdvanceClicked);

    // Load default lesson
    m_model.setText(
        "The quick brown fox jumps over the lazy dog\n"
        "Pack my box with five dozen liquor jugs\n"
        "How vexingly quick daft zebras jump\n"
        "The five boxing wizards jump quickly"
    );
    updateDisplay();
}

TrainingScreen::~TrainingScreen()
{
    delete ui;
}

void TrainingScreen::setLesson(const QString &text)
{
    m_model.setText(text);
    updateDisplay();
}

void TrainingScreen::resetSession()
{
    m_model.resetPosition();
    m_model.resetCounters();
    updateDisplay();
}

void TrainingScreen::onAdvanceClicked()
{
    if (!m_model.isFinished()) {
        m_model.advance();
        updateDisplay();
        if (m_model.isFinished())
            emit trainingFinished();
    }
}

void TrainingScreen::updateDisplay()
{
    // Previous line (greyed out)
    ui->labelPrevLine->setText(m_model.previousLine().toHtmlEscaped());

    if (m_model.isFinished()) {
        ui->labelCurrLine->setText("<span style='color:#4a9;'>✓ Done!</span>");
        return;
    }

    const QString typed   = m_model.typedPart().toHtmlEscaped();
    const QString cur     = m_model.currentChar().toHtmlEscaped();
    const QString remain  = m_model.remainingPart().mid(1).toHtmlEscaped(); // skip current char

    QString html;
    html += "<span style='background:#cfe8ff;'>" + typed + "</span>";
    if (!cur.isEmpty())
        html += "<span style='background:#ffe08a; font-weight:bold;'>" + cur + "</span>";
    html += "<span>" + remain + "</span>";

    ui->labelCurrLine->setText(html);
}

void TrainingScreen::buildKeyboard()
{
    QGridLayout *kbGrid = new QGridLayout();
    kbGrid->setSpacing(3);

    for (int row = 0; row < KEY_ROWS.size(); ++row) {
        int col = 0;
        for (const QString &key : KEY_ROWS[row]) {
            if (key.isEmpty()) {
                QPushButton *space = new QPushButton("Space");
                space->setObjectName("key_Space");
                space->setFocusPolicy(Qt::NoFocus);
                space->setMinimumWidth(180);
                space->setMinimumHeight(30);
                kbGrid->addWidget(space, row, col, 1, 5);
                col += 5;
                continue;
            }
            QPushButton *btn = new QPushButton(key);
            btn->setObjectName("key_" + key);
            btn->setFocusPolicy(Qt::NoFocus);
            if (key.length() > 1) btn->setMinimumWidth(44);
            else { btn->setMinimumWidth(30); btn->setMaximumWidth(38); }
            btn->setMinimumHeight(30);
            btn->setMaximumHeight(34);
            kbGrid->addWidget(btn, row, col);
            ++col;
        }
    }

    // Clear existing layout items and add grid
    QLayout *kbLayout = ui->frameKeyboard->layout();
    while (QLayoutItem *item = kbLayout->takeAt(0)) {
        delete item->widget(); delete item;
    }
    kbLayout->addItem(kbGrid);
    ui->frameKeyboard->setStyleSheet("QFrame { background: #e8e8e8; border-top: 1px solid #ccc; }");
}
