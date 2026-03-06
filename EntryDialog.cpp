#include "EntryDialog.h"
#include "ui_EntryDialog.h"
#include "DatabaseManager.h"
#include "EntryFactory.h"
#include <QMessageBox>
#include <QStatusBar>
#include <QTextEdit>

EntryDialog::EntryDialog(int userId, QWidget *parent)
    : QDialog(parent), ui(new Ui::EntryDialog), currentUserId(userId), editMode(false)
{
    ui->setupUi(this);

    ui->btnDelete->setVisible(true);


    ui->btnDelete->setEnabled(false);
    ui->btnDelete->setVisible(false);
    auto moods = DatabaseManager::instance().getMostUsedMoods(currentUserId);
    for (const auto& m : moods) {
        ui->comboBoxMood->addItem(m);
    }
    //connect(ui->btnSave, &QPushButton::clicked, this, &EntryDialog::on_btnSave_clicked);
    connect(ui->btnCancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(ui->btnCancel, &QPushButton::clicked, this, &QDialog::reject);

    ui->dateEdit->setDate(QDate::currentDate());
}

EntryDialog::EntryDialog(int userId, const Entry& entry, QWidget *parent)
    : QDialog(parent),
    ui(new Ui::EntryDialog),
    currentUserId(userId),
    editMode(true),
    editingEntryId(entry.getId())
{
    ui->setupUi(this);


    ui->btnDelete->setEnabled(true);
    ui->btnDelete->setVisible(true);
    auto moods = DatabaseManager::instance().getMostUsedMoods(currentUserId);
    for (const auto& m : moods) {
        ui->comboBoxMood->addItem(m);
    }

    //connect(ui->btnSave, &QPushButton::clicked, this, &EntryDialog::on_btnSave_clicked);
    connect(ui->btnCancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(ui->btnDelete, &QPushButton::clicked, this, &EntryDialog::on_btnDelete_clicked);

    ui->dateEdit->setDate(entry.getDate());
    ui->comboBoxMood->setCurrentText(entry.getMood());
    ui->textEditContent->setText(entry.getText());
}

EntryDialog::~EntryDialog()
{
    delete ui;
}

void EntryDialog::on_btnSave_clicked(){
    QString text = ui->textEditContent->toPlainText();
    QString mood = ui->comboBoxMood->currentText();
    QDate date = ui->dateEdit->date();

    if(editMode)
    {
        Entry entry(editingEntryId,
                    currentUserId,
                    ui->dateEdit->date(),
                    ui->comboBoxMood->currentText(),
                    ui->textEditContent->toPlainText());

        DatabaseManager::instance().updateEntry(entry);
    }
    else
    {
        Entry entry = EntryFactory::create(
            currentUserId,
            ui->dateEdit->date(),
            ui->comboBoxMood->currentText(),
            ui->textEditContent->toPlainText()
            );

        DatabaseManager::instance().addEntry(entry);
    }

    accept();
}

void EntryDialog::on_btnDelete_clicked(){
    auto reply = QMessageBox::question(this, "Точно хотите удалить?",
                                        "Вы уверены что хотите удалить навсегда?",
                                       QMessageBox::Yes | QMessageBox::No);
    if(reply == QMessageBox::Yes){
        DatabaseManager::instance().deleteEntry(editingEntryId);
        accept();
    }
}

void EntryDialog::on_btnReset_clicked() {
    if (ui->textEditContent->toPlainText() != originalText) {
        auto reply = QMessageBox::question(this, "Сброс",
                                           "Вы уверены, что хотите отменить все изменения в тексте?",
                                           QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::Yes) {
            ui->textEditContent->setPlainText(originalText);
        }
    }
}
