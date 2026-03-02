#include <QtTest>
#include "test_notemanager.h"

int main(int argc, char** argv)
{
    int status = 0;

    // Запускаем тесты NoteManager
    TestNoteManager testNoteManager;
    status |= QTest::qExec(&testNoteManager, argc, argv);

    // Запускаем тесты Note
    TestNote testNote;
    status |= QTest::qExec(&testNote, argc, argv);

    return status;
}
