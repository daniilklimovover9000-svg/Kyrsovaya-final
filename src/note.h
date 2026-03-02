#ifndef NOTE_H
#define NOTE_H

#include <QString>
#include <QDateTime>
#include <QJsonObject>

enum class NoteLabel {
    WORK,
    PERSONAL,
    STUDY,
    OTHER
};

class Note {
public:
    Note();
    Note(const QString& title, const QString& content, NoteLabel label);

    // Геттеры и сеттеры
    QString getId() const { return m_id; }
    void setId(const QString& id) { m_id = id; }

    QString getTitle() const { return m_title; }
    void setTitle(const QString& title) { m_title = title; }

    QString getContent() const { return m_content; }
    void setContent(const QString& content) { m_content = content; }

    NoteLabel getLabel() const { return m_label; }
    void setLabel(NoteLabel label) { m_label = label; }

    QDateTime getCreatedDate() const { return m_createdDate; }
    void setCreatedDate(const QDateTime& date) { m_createdDate = date; }

    QDateTime getModifiedDate() const { return m_modifiedDate; }
    void setModifiedDate(const QDateTime& date) { m_modifiedDate = date; }

    void updateModifiedDate() { m_modifiedDate = QDateTime::currentDateTime(); }

    QJsonObject toJson() const;
    void fromJson(const QJsonObject& json);

    static QString labelToString(NoteLabel label);
    static NoteLabel stringToLabel(const QString& str);

    bool operator==(const Note& other) const { return m_id == other.m_id; }

private:
    QString m_id;
    QString m_title;
    QString m_content;
    NoteLabel m_label;
    QDateTime m_createdDate;
    QDateTime m_modifiedDate;
};

#endif // NOTE_H
