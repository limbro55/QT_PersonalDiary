#ifndef ENTRYDIALOG_H
#define ENTRYDIALOG_H

#pragma once

#include <QDialog>
#include "Entry.h"

QT_BEGIN_NAMESPACE
namespace Ui { class EntryDialog; }
QT_END_NAMESPACE

class EntryDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EntryDialog(int userId, QWidget *parent = nullptr);
    EntryDialog(int userId, const Entry& entry, QWidget *parent = nullptr);
    ~EntryDialog();

private slots:
    void on_btnSave_clicked();
    void on_btnDelete_clicked();
    void on_btnReset_clicked();

private:
    Ui::EntryDialog *ui;
    int currentUserId;
    bool editMode = false;
    int editingEntryId = -1;
    QString originalText;
};

#endif // ENTRYDIALOG_H
