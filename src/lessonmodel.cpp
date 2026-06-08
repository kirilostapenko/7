#include "lessonmodel.h"

LessonModel::LessonModel()
{
    setText("Type this text\nLine two here\nAnd line three");
}

void LessonModel::setText(const QString &text)
{
    m_fullText = text;
    QString normalized = text;
    normalized.replace("\r\n", "\n");
    m_lines = normalized.split('\n');
    resetPosition();
    resetCounters();
}

QString LessonModel::currentLine() const
{
    if (m_lineIndex < 0 || m_lineIndex >= m_lines.size())
        return QString();
    return m_lines[m_lineIndex];
}

QString LessonModel::previousLine() const
{
    if (m_lineIndex <= 0)
        return QString();
    return m_lines[m_lineIndex - 1];
}

bool LessonModel::isFinished() const
{
    if (m_lines.isEmpty()) return true;
    if (m_lineIndex >= m_lines.size()) return true;
    if (m_lineIndex == m_lines.size() - 1 &&
        m_charIndex >= m_lines[m_lineIndex].size())
        return true;
    return false;
}

QString LessonModel::typedPart() const
{
    const QString line = currentLine();
    if (line.isEmpty()) return QString();
    return line.left(m_charIndex);
}

QString LessonModel::remainingPart() const
{
    const QString line = currentLine();
    if (line.isEmpty()) return QString();
    return line.mid(m_charIndex);
}

QString LessonModel::currentChar() const
{
    const QString line = currentLine();
    if (line.isEmpty() || m_charIndex >= line.size()) return QString();
    return QString(line[m_charIndex]);
}

bool LessonModel::advance()
{
    if (isFinished()) return false;

    const QString line = currentLine();
    if (m_charIndex < line.size()) {
        ++m_charIndex;
    }

    // If we've reached the end of this line, move to next
    if (m_charIndex >= line.size()) {
        if (m_lineIndex < m_lines.size() - 1) {
            ++m_lineIndex;
            m_charIndex = 0;
        }
        // If last line – stays at end (isFinished() returns true)
    }

    return true;
}

void LessonModel::backspace()
{
    if (m_charIndex > 0) {
        --m_charIndex;
    } else if (m_lineIndex > 0) {
        --m_lineIndex;
        m_charIndex = m_lines[m_lineIndex].size();
    }
}

void LessonModel::resetPosition()
{
    m_lineIndex = 0;
    m_charIndex = 0;
}

void LessonModel::recordInput(bool correct)
{
    ++m_totalTyped;
    if (correct) ++m_correctTyped;
}

void LessonModel::resetCounters()
{
    m_totalTyped   = 0;
    m_correctTyped = 0;
}

void LessonModel::clampPosition()
{
    if (m_lines.isEmpty()) { m_lineIndex = 0; m_charIndex = 0; return; }
    m_lineIndex = qBound(0, m_lineIndex, m_lines.size() - 1);
    m_charIndex = qBound(0, m_charIndex, m_lines[m_lineIndex].size());
}
