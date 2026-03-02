#include "mainwindow.h"
#include "notemanager.h"
#include "notewidget.h"
#include <QScrollArea>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QComboBox>
#include <QLabel>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QMessageBox>
#include <QCloseEvent>
#include <QDir>
#include <QApplication>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_noteManager(NoteManager::instance())
    , m_dataFile(QApplication::applicationDirPath() + "/data/notes.json")
    , m_hasUnsavedChanges(false)
{
    setupUI();
    loadNotes();
    refreshNotesDisplay();
}

MainWindow::~MainWindow()
{
    saveNotes();
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    if (confirmSaveIfNeeded()) {
        saveNotes();
        event->accept();
    } else {
        event->ignore();
    }
}

void MainWindow::setupUI()
{
    setWindowTitle("Менеджер заметок");
    resize(800, 600);

    // Создаем центральный виджет
    auto* centralWidget = new QWidget(this);
    auto* mainLayout = new QVBoxLayout(centralWidget);

    // Панель инструментов
    auto* toolbar = new QToolBar(this);
    addToolBar(toolbar);

    // Создаем панель фильтрации
    auto* filterWidget = new QWidget(this);
    auto* filterLayout = new QHBoxLayout(filterWidget);
    filterLayout->setContentsMargins(0, 0, 0, 0);

    filterLayout->addWidget(new QLabel("Фильтр по метке:", this));

    m_filterCombo = new QComboBox(this);
    m_filterCombo->addItem("Все заметки", -1);
    m_filterCombo->addItem("Работа", static_cast<int>(NoteLabel::WORK));
    m_filterCombo->addItem("Личное", static_cast<int>(NoteLabel::PERSONAL));
    m_filterCombo->addItem("Учеба", static_cast<int>(NoteLabel::STUDY));
    m_filterCombo->addItem("Другое", static_cast<int>(NoteLabel::OTHER));

    filterLayout->addWidget(m_filterCombo);
    filterLayout->addStretch();

    m_createButton = new QPushButton("Создать заметку", this);
    filterLayout->addWidget(m_createButton);

    m_saveAllButton = new QPushButton("Сохранить все", this);
    filterLayout->addWidget(m_saveAllButton);

    mainLayout->addWidget(filterWidget);

    // Область прокрутки для заметок
    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_notesContainer = new QWidget();
    m_notesLayout = new QVBoxLayout(m_notesContainer);
    m_notesLayout->setAlignment(Qt::AlignTop);
    m_notesLayout->setSpacing(10);

    m_scrollArea->setWidget(m_notesContainer);
    mainLayout->addWidget(m_scrollArea);

    setCentralWidget(centralWidget);

    // Подключаем сигналы
    connect(m_createButton, &QPushButton::clicked, this, &MainWindow::onCreateNote);
    connect(m_saveAllButton, &QPushButton::clicked, this, &MainWindow::onSaveAll);
    connect(m_filterCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onFilterChanged);

    // Создаем меню
    auto* fileMenu = menuBar()->addMenu("Файл");

    auto* saveAction = fileMenu->addAction("Сохранить все");
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::onSaveAll);

    fileMenu->addSeparator();

    auto* exitAction = fileMenu->addAction("Выход");
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    statusBar()->showMessage("Готово");
}

void MainWindow::loadNotes()
{
    m_noteManager.loadFromFile(m_dataFile);
}

void MainWindow::saveNotes()
{
    if (m_noteManager.saveToFile(m_dataFile)) {
        m_hasUnsavedChanges = false;
        statusBar()->showMessage("Заметки сохранены", 2000);
    } else {
        statusBar()->showMessage("Ошибка при сохранении", 2000);
    }
}

void MainWindow::clearNotesDisplay()
{
    qDeleteAll(m_noteWidgets);
    m_noteWidgets.clear();

    // Очищаем layout
    QLayoutItem* item;
    while ((item = m_notesLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }
}

void MainWindow::refreshNotesDisplay()
{
    clearNotesDisplay();

    QVector<Note> notes;
    int filterValue = m_filterCombo->currentData().toInt();

    if (filterValue >= 0) {
        notes = m_noteManager.getNotesByLabel(static_cast<NoteLabel>(filterValue));
    } else {
        notes = m_noteManager.getAllNotes();
    }

    for (const auto& note : notes) {
        auto* widget = new NoteWidget(note, m_notesContainer);
        m_notesLayout->addWidget(widget);
        m_noteWidgets[note.getId()] = widget;

        connect(widget, &NoteWidget::noteChanged,
                this, &MainWindow::onNoteChanged);
        connect(widget, &NoteWidget::noteDeleted,
                this, &MainWindow::onNoteDeleted);
    }

    if (notes.isEmpty()) {
        auto* emptyLabel = new QLabel("Нет заметок. Создайте новую заметку!",
                                      m_notesContainer);
        emptyLabel->setAlignment(Qt::AlignCenter);
        m_notesLayout->addWidget(emptyLabel);
    }
}

bool MainWindow::confirmSaveIfNeeded()
{
    if (!m_hasUnsavedChanges) {
        return true;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Несохраненные изменения",
        "У вас есть несохраненные изменения. Сохранить перед выходом?",
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel
        );

    if (reply == QMessageBox::Save) {
        saveNotes();
        return true;
    } else if (reply == QMessageBox::Discard) {
        return true;
    } else {
        return false;
    }
}

void MainWindow::onCreateNote()
{
    Note newNote("Новая заметка", "", NoteLabel::OTHER);
    if (m_noteManager.addNote(newNote)) {
        m_hasUnsavedChanges = true;
        refreshNotesDisplay();
        statusBar()->showMessage("Заметка создана", 2000);
    }
}

void MainWindow::onNoteChanged(const Note& note)
{
    if (m_noteManager.updateNote(note.getId(), note)) {
        m_hasUnsavedChanges = true;
    }
}

void MainWindow::onNoteDeleted(const QString& id)
{
    if (m_noteManager.deleteNote(id)) {
        m_hasUnsavedChanges = true;
        refreshNotesDisplay();
        statusBar()->showMessage("Заметка удалена", 2000);
    }
}

void MainWindow::onFilterChanged(int)
{
    refreshNotesDisplay();
}

void MainWindow::onSaveAll()
{
    // Обновляем заметки из виджетов перед сохранением
    for (auto it = m_noteWidgets.begin(); it != m_noteWidgets.end(); ++it) {
        onNoteChanged(it.value()->getNote());
    }
    saveNotes();
}
