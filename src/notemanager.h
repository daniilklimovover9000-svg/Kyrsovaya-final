#ifndef NOTEMANAGER_H
#define NOTEMANAGER_H

#include <QObject>
#include <QVector>
#include <QString>
#include <QFileInfo>
#include <QDir>
#include "note.h"

class NoteManager : public QObject
{
    Q_OBJECT

public:
    static NoteManager& instance();

    bool addNote(const Note& note);
    bool updateNote(const QString& id, const Note& note);
    bool deleteNote(const QString& id);
    Note getNote(const QString& id) const;
    QVector<Note> getAllNotes() const { return m_notes; }
    QVector<Note> getNotesByLabel(NoteLabel label) const;
    void clear();

    bool loadFromFile(const QString& filename);
    bool saveToFile(const QString& filename) const;
    bool notesExist(const QString& filename) const;

private:
    NoteManager() = default;
    ~NoteManager() = default;
    NoteManager(const NoteManager&) = delete;
    NoteManager& operator=(const NoteManager&) = delete;

    bool validateAndCreatePath(const QString& filename) const;

    QVector<Note> m_notes;
};

#endif
