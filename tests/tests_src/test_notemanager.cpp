#include "test_notemanager.h"
#include "../../src/notemanager.h"
#include "../../src/note.h"
#include <QFile>
#include <QDir>
#include <QTemporaryFile>
#include <QJsonDocument>
#include <QJsonArray>


void TestNoteManager::initTestCase()
{

    QDir().mkpath("test_data");
    NoteManager::instance().clear();
}

void TestNoteManager::cleanupTestCase()
{

    QFile::remove("test_data/notes.json");
    QFile::remove("test_data/empty.json");
    QDir().rmdir("test_data");
}

void TestNoteManager::init()
{
    NoteManager::instance().clear();
}

void TestNoteManager::cleanup()
{
    NoteManager::instance().clear();
}

void TestNoteManager::testAddNote()
{
    auto& manager = NoteManager::instance();

    Note note("Test Title", "Test Content", NoteLabel::WORK);
    QVERIFY(manager.addNote(note));

    auto notes = manager.getAllNotes();
    QCOMPARE(notes.size(), 1);
    QCOMPARE(notes[0].getTitle(), "Test Title");


    QVERIFY(!manager.addNote(note));
}

void TestNoteManager::testUpdateNote()
{
    auto& manager = NoteManager::instance();

    Note note("Original", "Content", NoteLabel::WORK);
    manager.addNote(note);

    Note updatedNote = note;
    updatedNote.setTitle("Updated");
    updatedNote.setContent("New Content");
    updatedNote.setLabel(NoteLabel::PERSONAL);

    QVERIFY(manager.updateNote(note.getId(), updatedNote));

    auto retrievedNote = manager.getNote(note.getId());
    QCOMPARE(retrievedNote.getTitle(), "Updated");
    QCOMPARE(retrievedNote.getContent(), "New Content");
    QCOMPARE(retrievedNote.getLabel(), NoteLabel::PERSONAL);


    QVERIFY(!manager.updateNote("non-existent-id", note));
}

void TestNoteManager::testDeleteNote()
{
    auto& manager = NoteManager::instance();

    Note note1("Note 1", "Content 1", NoteLabel::WORK);
    Note note2("Note 2", "Content 2", NoteLabel::PERSONAL);

    manager.addNote(note1);
    manager.addNote(note2);

    QCOMPARE(manager.getAllNotes().size(), 2);

    QVERIFY(manager.deleteNote(note1.getId()));
    QCOMPARE(manager.getAllNotes().size(), 1);


    QVERIFY(!manager.deleteNote("non-existent-id"));
}

void TestNoteManager::testGetNote()
{
    auto& manager = NoteManager::instance();

    Note note("Test", "Content", NoteLabel::STUDY);
    manager.addNote(note);

    auto retrievedNote = manager.getNote(note.getId());
    QCOMPARE(retrievedNote.getId(), note.getId());
    QCOMPARE(retrievedNote.getTitle(), note.getTitle());

    auto emptyNote = manager.getNote("non-existent");
    QVERIFY(emptyNote.getId().isEmpty());
}

void TestNoteManager::testGetNotesByLabel()
{
    auto& manager = NoteManager::instance();

    manager.addNote(Note("Work 1", "Content", NoteLabel::WORK));
    manager.addNote(Note("Work 2", "Content", NoteLabel::WORK));
    manager.addNote(Note("Personal", "Content", NoteLabel::PERSONAL));
    manager.addNote(Note("Study", "Content", NoteLabel::STUDY));

    auto workNotes = manager.getNotesByLabel(NoteLabel::WORK);
    QCOMPARE(workNotes.size(), 2);

    auto personalNotes = manager.getNotesByLabel(NoteLabel::PERSONAL);
    QCOMPARE(personalNotes.size(), 1);

    auto otherNotes = manager.getNotesByLabel(NoteLabel::OTHER);
    QCOMPARE(otherNotes.size(), 0);
}

void TestNoteManager::testSingletonInstance()
{
    auto& manager1 = NoteManager::instance();
    auto& manager2 = NoteManager::instance();

    QVERIFY(&manager1 == &manager2);

    manager1.addNote(Note("Test", "Content", NoteLabel::WORK));
    QCOMPARE(manager2.getAllNotes().size(), 1);
}

void TestNoteManager::testSaveLoadNotes()
{
    auto& manager = NoteManager::instance();

    manager.addNote(Note("Test1", "Content1", NoteLabel::WORK));
    manager.addNote(Note("Test2", "Content2", NoteLabel::PERSONAL));


    QString testFile = "test_data/notes.json";
    QVERIFY(manager.saveToFile(testFile));


    manager.clear();
    QVERIFY(manager.loadFromFile(testFile));


    auto notes = manager.getAllNotes();
    QCOMPARE(notes.size(), 2);
    QCOMPARE(notes[0].getTitle(), "Test1");
    QCOMPARE(notes[1].getTitle(), "Test2");
}

void TestNoteManager::testNotesExist()
{
    auto& manager = NoteManager::instance();

    QString testFile = "test_data/notes.json";


    manager.addNote(Note("Test", "Content", NoteLabel::WORK));
    manager.saveToFile(testFile);


    QVERIFY(manager.notesExist(testFile));
    QVERIFY(!manager.notesExist("test_data/nonexistent.json"));
}

void TestNoteManager::testLoadNonExistentFile()
{
    auto& manager = NoteManager::instance();


    QVERIFY(!manager.loadFromFile("test_data/nonexistent.json"));
    QVERIFY(manager.getAllNotes().isEmpty());
}

void TestNoteManager::testSaveEmptyNotes()
{
    auto& manager = NoteManager::instance();


    QString testFile = "test_data/empty.json";
    QVERIFY(manager.saveToFile(testFile));


    manager.clear();
    QVERIFY(manager.loadFromFile(testFile));
    QVERIFY(manager.getAllNotes().isEmpty());
}


void TestNote::initTestCase()
{
}

void TestNote::testNoteCreation()
{
    Note note("Title", "Content", NoteLabel::WORK);

    QCOMPARE(note.getTitle(), "Title");
    QCOMPARE(note.getContent(), "Content");
    QCOMPARE(note.getLabel(), NoteLabel::WORK);
    QVERIFY(!note.getId().isEmpty());
    QVERIFY(note.getCreatedDate().isValid());
    QVERIFY(note.getModifiedDate().isValid());
}

void TestNote::testNoteSetters()
{
    Note note;

    note.setTitle("New Title");
    note.setContent("New Content");
    note.setLabel(NoteLabel::PERSONAL);

    QCOMPARE(note.getTitle(), "New Title");
    QCOMPARE(note.getContent(), "New Content");
    QCOMPARE(note.getLabel(), NoteLabel::PERSONAL);
}

void TestNote::testNoteSerialization()
{
    Note original("Serialization Test", "Test Content", NoteLabel::STUDY);


    QJsonObject json = original.toJson();


    Note restored;
    restored.fromJson(json);

    QCOMPARE(restored.getTitle(), original.getTitle());
    QCOMPARE(restored.getContent(), original.getContent());
    QCOMPARE(restored.getLabel(), original.getLabel());
    QCOMPARE(restored.getId(), original.getId());
}

void TestNote::testLabelConversion()
{

    QCOMPARE(Note::labelToString(NoteLabel::WORK), "WORK");
    QCOMPARE(Note::labelToString(NoteLabel::PERSONAL), "PERSONAL");
    QCOMPARE(Note::labelToString(NoteLabel::STUDY), "STUDY");
    QCOMPARE(Note::labelToString(NoteLabel::OTHER), "OTHER");

    QCOMPARE(Note::stringToLabel("WORK"), NoteLabel::WORK);
    QCOMPARE(Note::stringToLabel("PERSONAL"), NoteLabel::PERSONAL);
    QCOMPARE(Note::stringToLabel("STUDY"), NoteLabel::STUDY);
    QCOMPARE(Note::stringToLabel("OTHER"), NoteLabel::OTHER);
    QCOMPARE(Note::stringToLabel("UNKNOWN"), NoteLabel::OTHER);
}

void TestNote::testNoteEquality()
{
    Note note1("Test", "Content", NoteLabel::WORK);
    Note note2("Test", "Content", NoteLabel::WORK); // Другой ID


    QVERIFY(!(note1 == note2));
}

void TestNote::testUpdateModifiedDate()
{
    Note note("Test", "Content", NoteLabel::WORK);
    QDateTime originalModified = note.getModifiedDate();

    QTest::qSleep(10);

    note.updateModifiedDate();
    QVERIFY(note.getModifiedDate() > originalModified);
}
