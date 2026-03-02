#ifndef TEST_NOTEMANAGER_H
#define TEST_NOTEMANAGER_H

#include <QObject>
#include <QtTest>

class TestNoteManager : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    // Тесты для NoteManager
    void testAddNote();
    void testUpdateNote();
    void testDeleteNote();
    void testGetNote();
    void testGetNotesByLabel();
    void testSingletonInstance();

    // Тесты для файловых операций
    void testSaveLoadNotes();
    void testNotesExist();
    void testLoadNonExistentFile();
    void testSaveEmptyNotes();
};

class TestNote : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();

    void testNoteCreation();
    void testNoteSetters();
    void testNoteSerialization();
    void testLabelConversion();
    void testNoteEquality();
    void testUpdateModifiedDate();
};

#endif // TEST_NOTEMANAGER_H
