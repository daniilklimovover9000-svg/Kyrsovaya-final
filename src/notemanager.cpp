#include "notemanager.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDir>
#include <QDebug>

NoteManager& NoteManager::instance()
{
    static NoteManager manager;
    return manager;
}

bool NoteManager::addNote(const Note& note)
{
    for (const auto& n : m_notes) {
        if (n.getId() == note.getId()) {
            return false;
        }
    }
    m_notes.append(note);
    return true;
}

bool NoteManager::updateNote(const QString& id, const Note& note)
{
    for (int i = 0; i < m_notes.size(); ++i) {
        if (m_notes[i].getId() == id) {
            m_notes[i] = note;
            return true;
        }
    }
    return false;
}

bool NoteManager::deleteNote(const QString& id)
{
    for (int i = 0; i < m_notes.size(); ++i) {
        if (m_notes[i].getId() == id) {
            m_notes.removeAt(i);
            return true;
        }
    }
    return false;
}

Note NoteManager::getNote(const QString& id) const
{
    for (const auto& note : m_notes) {
        if (note.getId() == id) {
            return note;
        }
    }
    return Note();
}

QVector<Note> NoteManager::getNotesByLabel(NoteLabel label) const
{
    QVector<Note> result;
    for (const auto& note : m_notes) {
        if (note.getLabel() == label) {
            result.append(note);
        }
    }
    return result;
}

void NoteManager::clear()
{
    m_notes.clear();
}

bool NoteManager::loadFromFile(const QString& filename)
{
    if (!QFile::exists(filename)) {
        return false;
    }

    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Cannot open file for reading:" << file.errorString();
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) {
        qWarning() << "Invalid JSON format";
        return false;
    }

    m_notes.clear();
    QJsonArray array = doc.array();
    for (const auto& item : array) {
        if (item.isObject()) {
            Note note;
            note.fromJson(item.toObject());
            m_notes.append(note);
        }
    }

    return true;
}

bool NoteManager::saveToFile(const QString& filename) const
{
    if (!validateAndCreatePath(filename)) {
        return false;
    }

    QJsonArray array;
    for (const auto& note : m_notes) {
        array.append(note.toJson());
    }

    QJsonDocument doc(array);
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning() << "Cannot open file for writing:" << file.errorString();
        return false;
    }

    file.write(doc.toJson());
    file.close();
    return true;
}

bool NoteManager::notesExist(const QString& filename) const
{
    return QFile::exists(filename);
}

bool NoteManager::validateAndCreatePath(const QString& filename) const
{
    QFileInfo fileInfo(filename);
    QDir dir;
    return dir.mkpath(fileInfo.path());
}
