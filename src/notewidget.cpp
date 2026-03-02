#include "notewidget.h"
#include <QTextEdit>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

NoteWidget::NoteWidget(const Note& note, QWidget* parent)
    : QWidget(parent)
    , m_note(note)
    , m_hasChanges(false)
{
    setupUI();
    updateDisplay();
}

NoteWidget::~NoteWidget()
{
}

void NoteWidget::setupUI()
{
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(5);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    // Заголовок
    m_titleEdit = new QTextEdit(this);
    m_titleEdit->setMaximumHeight(40);
    m_titleEdit->setPlaceholderText("Заголовок заметки...");

    // Содержимое
    m_contentEdit = new QTextEdit(this);
    m_contentEdit->setPlaceholderText("Текст заметки...");

    // Нижняя панель с элементами управления
    auto* bottomLayout = new QHBoxLayout();

    m_labelCombo = new QComboBox(this);
    m_labelCombo->addItem("Работа", static_cast<int>(NoteLabel::WORK));
    m_labelCombo->addItem("Личное", static_cast<int>(NoteLabel::PERSONAL));
    m_labelCombo->addItem("Учеба", static_cast<int>(NoteLabel::STUDY));
    m_labelCombo->addItem("Другое", static_cast<int>(NoteLabel::OTHER));

    m_dateLabel = new QLabel(this);
    m_dateLabel->setStyleSheet("color: gray; font-size: 10px;");

    m_saveButton = new QPushButton("Сохранить", this);
    m_saveButton->setEnabled(false);
    m_saveButton->setStyleSheet("QPushButton:enabled { background-color: #4CAF50; color: white; }");

    m_deleteButton = new QPushButton("Удалить", this);
    m_deleteButton->setStyleSheet("background-color: #f44336; color: white;");

    bottomLayout->addWidget(m_labelCombo);
    bottomLayout->addWidget(m_dateLabel);
    bottomLayout->addStretch();
    bottomLayout->addWidget(m_saveButton);
    bottomLayout->addWidget(m_deleteButton);

    mainLayout->addWidget(m_titleEdit);
    mainLayout->addWidget(m_contentEdit);
    mainLayout->addLayout(bottomLayout);

    setLayout(mainLayout);

    // Устанавливаем стиль для виджета
    setStyleSheet("NoteWidget { border: 1px solid #ddd; border-radius: 5px; background-color: #f9f9f9; }");

    connect(m_saveButton, &QPushButton::clicked, this, &NoteWidget::onSaveClicked);
    connect(m_deleteButton, &QPushButton::clicked, this, &NoteWidget::onDeleteClicked);
    connect(m_titleEdit, &QTextEdit::textChanged, this, &NoteWidget::onContentChanged);
    connect(m_contentEdit, &QTextEdit::textChanged, this, &NoteWidget::onContentChanged);
    connect(m_labelCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &NoteWidget::onContentChanged);
}

void NoteWidget::updateDisplay()
{
    blockSignals(true);

    m_titleEdit->setText(m_note.getTitle());
    m_contentEdit->setText(m_note.getContent());

    int index = m_labelCombo->findData(static_cast<int>(m_note.getLabel()));
    if (index >= 0) {
        m_labelCombo->setCurrentIndex(index);
    }

    QString dateText = QString("Создано: %1\nИзменено: %2")
                           .arg(m_note.getCreatedDate().toString("dd.MM.yyyy hh:mm"))
                           .arg(m_note.getModifiedDate().toString("dd.MM.yyyy hh:mm"));
    m_dateLabel->setText(dateText);

    blockSignals(false);
    m_hasChanges = false;
    m_saveButton->setEnabled(false);
}

void NoteWidget::blockSignals(bool block)
{
    m_titleEdit->blockSignals(block);
    m_contentEdit->blockSignals(block);
    m_labelCombo->blockSignals(block);
}

void NoteWidget::setNote(const Note& note)
{
    m_note = note;
    updateDisplay();
}

Note NoteWidget::getNote() const
{
    Note updatedNote = m_note;
    updatedNote.setTitle(m_titleEdit->toPlainText());
    updatedNote.setContent(m_contentEdit->toPlainText());
    updatedNote.setLabel(static_cast<NoteLabel>(
        m_labelCombo->currentData().toInt()));
    return updatedNote;
}

void NoteWidget::onSaveClicked()
{
    Note updatedNote = getNote();
    updatedNote.updateModifiedDate();
    m_note = updatedNote;
    updateDisplay();
    m_hasChanges = false;
    m_saveButton->setEnabled(false);
    emit noteChanged(updatedNote);
}

void NoteWidget::onDeleteClicked()
{
    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Удаление заметки",
        "Вы уверены, что хотите удалить эту заметку?",
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        emit noteDeleted(m_note.getId());
    }
}

void NoteWidget::onContentChanged()
{
    if (!m_hasChanges) {
        m_hasChanges = true;
        m_saveButton->setEnabled(true);
    }
}
