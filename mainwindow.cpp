#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "DatabaseManager.h"
#include <QDebug>
#include "EntryDialog.h"
#include <QLineEdit>
#include <QComboBox>
#include <QCalendarWidget>
#include <QCalendar>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QFileDialog>
#include <QFile>
#include <QMessageBox>

MainWindow::MainWindow(int userId, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , currentUserId(userId)
{
    ui->setupUi(this);

    QLineEdit* searchLineEdit = new QLineEdit(this);
    searchLineEdit->setPlaceholderText("Search...");
    searchLineEdit->setMaximumWidth(200);
    ui->mainToolBar->addWidget(searchLineEdit);
    ui->listWidgetEntries->setContextMenuPolicy(Qt::CustomContextMenu);

    QComboBox* moodFilter = new QComboBox(this);

    ui->actionNewEntry->setShortcut(QKeySequence("Ctrl+N"));
    ui->actionDeleteEntry->setShortcut(QKeySequence("Del"));
    ui->actionExportJSON->setShortcut(QKeySequence("Ctrl+E"));
    ui->actionShowAll->setShortcut(QKeySequence("Ctrl+R"));
    moodFilter->addItems({"All Moods", "Happy", "Neutral", "Excited", "Anxious"});
    ui->mainToolBar->addWidget(moodFilter);
    connect(ui->listWidgetEntries, &QListWidget::itemDoubleClicked,
            this, &MainWindow::on_listWidgetEntries_itemDoubleClicked);

    connect(ui->actionNewEntry, &QAction::triggered, this, &MainWindow::on_actionNewEntry_triggered);
    connect(ui->actionDeleteEntry, &QAction::triggered, this, &MainWindow::on_actionDeleteEntry_triggered);
    connect(ui->listWidgetEntries, &QListWidget::itemClicked, this, &MainWindow::on_listWidgetEntries_itemClicked);
    connect(searchLineEdit, &QLineEdit::textChanged, this, [this](const QString& text) {
        this->refreshEntries(text);
    });

    connect(ui->calendarWidget, &QCalendarWidget::clicked, this, [this](const QDate &date){
        this->refreshEntriesByDate(date);});
    connect(moodFilter, &QComboBox::currentTextChanged, this, [this](const QString& mood) {
        this->refreshEntriesByMood(mood);
    });
    connect(ui->listWidgetEntries, &QListWidget::customContextMenuRequested, this,&MainWindow::on_listWidgetEntries_customContextMenuRequested);
    DatabaseManager::instance().addObserver(this);

    connect(ui->actionShowAll, &QAction::triggered, this, [this]() {
        ui->calendarWidget->setSelectedDate(QDate::currentDate()); // Сброс визуально
        refreshEntries(""); // Показать всё
        ui->textEditPreview->clear(); // Очистить превью
        ui->labelDate->setText("Date: -");
        ui->labelMood->setText("Mood: -");
        statusBar()->showMessage("All entries restored", 2000);
    });

    connect(searchLineEdit, &QLineEdit::textChanged, this, [this](const QString& text){
        this->refreshEntries(text);
    });

    connect(ui->actionImportJSON, &QAction::triggered, this, &MainWindow::on_actionImportJSON_triggered);
    connect(ui->actionExportJSON, &QAction::triggered, this, &MainWindow::on_actionExportJSON_triggered);

    refreshEntries("");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::update(){
    refreshEntries("");
}

void MainWindow::refreshEntries(QString filterText) {
    ui->listWidgetEntries->clear();

    std::vector<Entry> allEntries = DatabaseManager::instance().getEntries(currentUserId);

    SearchByTextStrategy textStrategy;
    searchManager.setStrategy(&textStrategy);
    std::vector<Entry> filtered = searchManager.execute(allEntries, filterText);

    for (const auto& entry : filtered) {
        QListWidgetItem* item = new QListWidgetItem(entry.getDate().toString("dd.MM.yyyy") + " | " + entry.getMood());
        item->setData(Qt::UserRole, entry.getId());
        ui->listWidgetEntries->addItem(item);
    }
}

void MainWindow::on_listWidgetEntries_itemDoubleClicked(QListWidgetItem* item){
    int entryId = item -> data(Qt::UserRole).toInt();

    std::vector<Entry> entries = DatabaseManager::instance().getEntries(currentUserId);

    for(const auto& e : entries){
        if(e.getId() == entryId){
            EntryDialog dialog(currentUserId, e, this);
            dialog.exec();
            break;
        }
    }
}

void MainWindow::on_actionNewEntry_triggered(){
    EntryDialog dialog (currentUserId, this);
    dialog.exec();
}

void MainWindow::on_actionDeleteEntry_triggered(){
    QListWidgetItem* item = ui->listWidgetEntries->currentItem();
    if(!item) return;

    int entryId = item->data(Qt::UserRole).toInt();

    DatabaseManager::instance().deleteEntry(entryId);
}

void MainWindow::on_listWidgetEntries_itemClicked(QListWidgetItem *item){
    int entryId = item->data(Qt::UserRole).toInt();
    std::vector<Entry> entries = DatabaseManager::instance().getEntries(currentUserId);

    for(const auto& e : entries){
        if(e.getId() == entryId){
            ui->labelDate->setText("<b>Date:</b> " + e.getDate().toString("dd.MM.yyyy"));
            ui->labelMood->setText("<b>Mood:</b> " + e.getMood());
            ui->textEditPreview->setPlainText(e.getText());
            break;
        }
    }
}

void MainWindow::refreshEntriesByMood(QString mood){
    ui->listWidgetEntries->clear();
    std::vector<Entry> allEntries = DatabaseManager::instance().getEntries(currentUserId);

    SearchByMoodStrategy moodStrategy;
    searchManager.setStrategy(&moodStrategy);

    std::vector<Entry> filtred = searchManager.execute(allEntries, mood);

    for(const auto&entry : filtred){
        QListWidgetItem* item = new QListWidgetItem(entry.getDate().toString("dd.MM.yyyy")+ "|" + entry.getMood());
        item->setData(Qt::UserRole, entry.getId());
        ui->listWidgetEntries->addItem(item);
    }
}

void MainWindow::on_listWidgetEntries_customContextMenuRequested(const QPoint &pos){
    QListWidgetItem *item = ui->listWidgetEntries->itemAt(pos);
    if(!item) return;

    QMenu menu(this);
    QAction *editAct = menu.addAction("Изменить запись");
    QAction *delAct = menu.addAction("Удалить запись");

    QAction *selected = menu.exec(ui->listWidgetEntries->mapToGlobal(pos));

    delAct->setIconVisibleInMenu(true);

    if(selected == editAct){
        on_listWidgetEntries_itemDoubleClicked(item);
    }else if(selected == delAct){
        on_actionDeleteEntry_triggered();
    }
}

void MainWindow::refreshEntriesByDate(const QDate &date){
    ui->listWidgetEntries->clear();
    std::vector<Entry> allEntries = DatabaseManager::instance().getEntries(currentUserId);

    SearchByDateStrategy dateStrategy;
    searchManager.setStrategy(&dateStrategy);

    auto filtered = searchManager.execute(allEntries, date.toString("yyyy.MM.dd"));

    for(const auto& entry : filtered){
        addEntryToUi(entry);
    }

    if(filtered.empty()){
        statusBar()->showMessage("Нет записей за " + date.toString("dd.MM.yyyy"), 2000);
    }
}

void MainWindow::addEntryToUi(const Entry& entry){
    QListWidgetItem* item = new QListWidgetItem(
        entry.getDate().toString("dd.MM.yyyy") + " | " + entry.getMood() + "\n" + entry.getShortPreview());
    item->setData(Qt::UserRole, entry.getId());

    if(entry.getMood() == "Happy"){
        item->setBackground(QColor(200, 255, 200));
    }else if (entry.getMood() == "Sad") {
        item->setBackground(QColor(200, 200, 255));
    } else if (entry.getMood() == "Anxious") {
        item->setBackground(QColor(255, 200, 200));
    } else if (entry.getMood() == "Excited") {
        item->setBackground(QColor(255, 255, 200));
    }
    ui->listWidgetEntries->addItem(item);

    ui->listWidgetEntries->scrollToItem(item);
    ui->listWidgetEntries->setCurrentItem(item);
}

void MainWindow::on_actionExportJSON_triggered(){
    std::vector<Entry> allEntries = DatabaseManager::instance().getEntries(currentUserId);

    if(allEntries.empty()){
        QMessageBox::information(this, "Экспорт ", "Нет записей для экспорта.");
        return;
    }

    QJsonArray entriesArray;
    for(const auto& entry : allEntries){
        QJsonObject entryObject;
        entryObject["id"] = entry.getId();
        entryObject["date"] = entry.getDate().toString("yyyy-MM-dd");
        entryObject["mood"] = entry.getMood();
        entryObject["text"] = entry.getText();
        entriesArray.append(entryObject);
    }

    QJsonDocument doc(entriesArray);

    QString filename = QFileDialog::getSaveFileName(this,
                                                    "Экспорт в JSON", "", "JSON Files (*.json)");
    if(filename.isEmpty()) return;

    QFile file(filename);
    if(file.open(QIODevice::WriteOnly)){
        file.write(doc.toJson());
        file.close();
        statusBar()->showMessage("Данные успешно экспортированны в " + filename, 3000);
    }else{
        QMessageBox::critical(this, "Ошибка", "не удалось сохранить файл.");
    }
}

void MainWindow::on_actionImportJSON_triggered(){
    QString fileName = QFileDialog::getOpenFileName(this, "Выберите файл для импорта",
                                                    "", "JSON Files (*.json)");
    if(fileName.isEmpty()) return;

    QFile file(fileName);
    if(!file.open(QIODevice::ReadOnly)){
        QMessageBox::critical(this, "Ошибка", "Не удалось открыть файл.");
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if(!doc.isArray()){
        QMessageBox::warning(this, "Ошибка", "Неверный формат JSON.");
        return;
    }

    QJsonArray jsonArray = doc.array();
    int count = 0;

    for (int i = 0; i < jsonArray.size(); ++i){
        QJsonObject entryJson = jsonArray[i].toObject();

        QDate date = QDate::fromString(entryJson["date"].toString(), "yyyy-MM-dd");
        QString mood = entryJson["mood"].toString();
        QString text = entryJson["text"].toString();

        if (date.isValid() && !text.isEmpty()) {
            Entry newEntry(0, currentUserId, date, mood, text);
            DatabaseManager::instance().addEntry(newEntry);
            count++;
        }
    }

    refreshEntries("");
    statusBar()->showMessage(QString("Импорт завершет! Добавлено записей: %1").arg(count), 5000);
}
