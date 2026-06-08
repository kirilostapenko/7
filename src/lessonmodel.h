#pragma once

#include <QString>
#include <QStringList>

// LessonModel stores the full text of a lesson split into lines,
// and tracks the current position (lineIndex, charIndex).
// It also tracks correct/incorrect input counts for accuracy.
class LessonModel
{
public:
    LessonModel();

    // Load a text (split by \n). Resets position and counters.
    void setText(const QString &text);

    // Returns the full text
    QString fullText() const { return m_fullText; }

    // Returns all lines
    QStringList lines() const { return m_lines; }

    // Position accessors
    int lineIndex() const { return m_lineIndex; }
    int charIndex() const { return m_charIndex; }

    // Returns the currently active line (or "" if out of bounds)
    QString currentLine() const;

    // Returns the previous line (or "" if at first line)
    QString previousLine() const;

    // Returns true if the entire text has been finished
    bool isFinished() const;

    // The part of the current line already typed (left of cursor)
    QString typedPart() const;

    // The remaining part of the current line (from cursor onward)
    QString remainingPart() const;

    // The current character to be typed (single char, or "" if at end)
    QString currentChar() const;

    // Advance position by one character (handles line transitions).
    // Returns true if successfully advanced, false if already at end.
    bool advance();

    // Move position back by one character (Backspace logic).
    void backspace();

    // Reset position to the beginning
    void resetPosition();

    // Counters
    int totalTyped()   const { return m_totalTyped; }
    int correctTyped() const { return m_correctTyped; }

    void recordInput(bool correct);
    void resetCounters();

private:
    QString     m_fullText;
    QStringList m_lines;
    int         m_lineIndex = 0;
    int         m_charIndex = 0;

    int m_totalTyped   = 0;
    int m_correctTyped = 0;

    void clampPosition();
};
