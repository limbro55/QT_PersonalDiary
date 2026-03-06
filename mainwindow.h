#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <vector>
#include "Entry.h"
#include "IObserver.h"
#include <QListWidgetItem>
#include "SearchManager.h"

QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow, public IObserver
{
    Q_OBJECT

public:
    MainWindow(int userId, QWidget *patern = nullptr);
    ~MainWindow();

    void update() override;

private:
    Ui::MainWindow *ui;
    int currentUserId;

    SearchManager searchManager;

    void refreshEntries(QString filterText);
    void on_listWidgetEntries_itemDoubleClicked(QListWidgetItem* item);
    void on_actionNewEntry_triggered();
    void on_actionDeleteEntry_triggered();
    void on_listWidgetEntries_itemClicked(QListWidgetItem* item);
    void refreshEntriesByMood(QString mood);
    void addEntryToUi(const Entry& entry);
    void refreshEntriesByDate(const QDate &date);
    void on_actionExportJSON_triggered();
    void on_actionImportJSON_triggered();

protected:
    void on_listWidgetEntries_customContextMenuRequested(const QPoint &pos);
};
#endif // MAINWINDOW_H
