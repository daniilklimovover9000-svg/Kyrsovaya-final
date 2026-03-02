#ifndef NOTEWIDGET_H
#define NOTEWIDGET_H

#include <QWidget>
#include "note.h"

// Forward declarations
class QTextEdit;
class QComboBox;
class QPushButton;
class QLabel;

class NoteWidget : public QWidget  // Q_OBJECT нужен, так как есть свои сигналы
{
    Q_OBJECT

public:
    explicit NoteWidget(const Note& note, QWidget* parent = nullptr);
    ~NoteWidget();

    void setNote(const Note& note);
    Note getNote() const;
    QString getId() const { return m_note.getId(); }

signals:
    void noteChanged(const Note& note);
    void noteDeleted(const QString& id);
    void noteClicked(const QString& id);

protected:
    void mouseDoubleClickEvent(QMouseEvent* event) override;

private slots:
    void onSaveClicked();
    void onDeleteClicked();
    void onContentChanged();

private:
    void setupUI();
    void updateDisplay();
    void blockSignals(bool block);

    Note m_note;
    QTextEdit* m_titleEdit;
    QTextEdit* m_contentEdit;
    QComboBox* m_labelCombo;
    QPushButton* m_saveButton;
    QPushButton* m_deleteButton;
    QLabel* m_dateLabel;
    bool m_hasChanges;
};

#endif // NOTEWIDGET_H
