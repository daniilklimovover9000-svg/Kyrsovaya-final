#include "note.h"
#include <QUuid>

Note::Note()
    : m_id(QUuid::createUuid().toString())
    , m_label(NoteLabel::OTHER)
    , m_createdDate(QDateTime::currentDateTime())
    , m_modifiedDate(QDateTime::currentDateTime())
{
}

Note::Note(const QString& title, const QString& content, NoteLabel label)
    : m_id(QUuid::createUuid().toString())
    , m_title(title)
    , m_content(content)
    , m_label(label)
    , m_createdDate(QDateTime::currentDateTime())
    , m_modifiedDate(QDateTime::currentDateTime())
{
}

QJsonObject Note::toJson() const
{
    QJsonObject json;
    json["id"] = m_id;
    json["title"] = m_title;
    json["content"] = m_content;
    json["label"] = labelToString(m_label);
    json["created"] = m_createdDate.toString(Qt::ISODate);
    json["modified"] = m_modifiedDate.toString(Qt::ISODate);
    return json;
}

void Note::fromJson(const QJsonObject& json)
{
    m_id = json["id"].toString();
    m_title = json["title"].toString();
    m_content = json["content"].toString();
    m_label = stringToLabel(json["label"].toString());
    m_createdDate = QDateTime::fromString(json["created"].toString(), Qt::ISODate);
    m_modifiedDate = QDateTime::fromString(json["modified"].toString(), Qt::ISODate);
}

QString Note::labelToString(NoteLabel label)
{
    switch(label) {
    case NoteLabel::WORK: return "WORK";
    case NoteLabel::PERSONAL: return "PERSONAL";
    case NoteLabel::STUDY: return "STUDY";
    case NoteLabel::OTHER: return "OTHER";
    default: return "OTHER";
    }
}

NoteLabel Note::stringToLabel(const QString& str)
{
    if (str == "WORK") return NoteLabel::WORK;
    if (str == "PERSONAL") return NoteLabel::PERSONAL;
    if (str == "STUDY") return NoteLabel::STUDY;
    return NoteLabel::OTHER;
}
