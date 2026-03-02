#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMap>
#include<QCloseEvent>
#include <QString>
#include "note.h"

// Forward declarations - важны для избежания циклических зависимостей
class QScrollArea;
class QVBoxLayout;
class QPushButton;
class QComboBox;
class QStackedWidget;
class QLabel;
class NoteWidget;
class NoteManager;

class MainWindow : public QMainWindow  // Q_OBJECT нужен, так как используем сигналы/слоты
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent* event) override;
    bool eventFilter(QObject* obj, QEvent* event) override;

private slots:
    void onCreateNote();
    void onNoteClicked(const QString& noteId);
    void onNoteChanged(const Note& note);
    void onNoteDeleted(const QString& id);
    void onFilterChanged(int index);
    void onSaveAll();
    void onBackToMainMenu();

private:
    void setupUI();
    void setupMainMenu();
    void setupEditView();
    void loadNotes();
    void saveNotes();
    void refreshNotesDisplay();
    void clearNotesDisplay();
    bool confirmSaveIfNeeded();
    void showMainMenu();
    void showEditView(const QString& noteId = QString());

    // UI элементы
    QStackedWidget* m_stackedWidget;

    // Главное меню
    QWidget* m_mainMenuWidget;
    QScrollArea* m_scrollArea;
    QWidget* m_notesContainer;
    QVBoxLayout* m_notesLayout;
    QComboBox* m_filterCombo;
    QPushButton* m_createButton;
    QPushButton* m_saveAllButton;

    // Режим редактирования
    QWidget* m_editViewWidget;
    NoteWidget* m_currentNoteWidget;
    QPushButton* m_backButton;
    QPushButton* m_saveButton;

    QMap<QString, NoteWidget*> m_noteWidgets;
    NoteManager& m_noteManager;
    QString m_dataFile;
    bool m_hasUnsavedChanges;
    QString m_currentEditingNoteId;
};

#endif // MAINWINDOW_H
