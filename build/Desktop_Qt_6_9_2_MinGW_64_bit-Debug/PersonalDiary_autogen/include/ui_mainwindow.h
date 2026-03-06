/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCalendarWidget>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionNewEntry;
    QAction *actionDeleteEntry;
    QAction *actionShowAll;
    QAction *actionExportJSON;
    QAction *actionImportJSON;
    QWidget *centralwidget;
    QHBoxLayout *horizontalLayout;
    QListWidget *listWidgetEntries;
    QVBoxLayout *verticalLayout;
    QCalendarWidget *calendarWidget;
    QLabel *labelDate;
    QLabel *labelMood;
    QTextEdit *textEditPreview;
    QMenuBar *menubar;
    QStatusBar *statusbar;
    QToolBar *mainToolBar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1100, 700);
        actionNewEntry = new QAction(MainWindow);
        actionNewEntry->setObjectName("actionNewEntry");
        actionDeleteEntry = new QAction(MainWindow);
        actionDeleteEntry->setObjectName("actionDeleteEntry");
        actionShowAll = new QAction(MainWindow);
        actionShowAll->setObjectName("actionShowAll");
        actionExportJSON = new QAction(MainWindow);
        actionExportJSON->setObjectName("actionExportJSON");
        actionImportJSON = new QAction(MainWindow);
        actionImportJSON->setObjectName("actionImportJSON");
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        horizontalLayout = new QHBoxLayout(centralwidget);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        listWidgetEntries = new QListWidget(centralwidget);
        listWidgetEntries->setObjectName("listWidgetEntries");
        listWidgetEntries->setMinimumSize(QSize(350, 0));

        horizontalLayout->addWidget(listWidgetEntries);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setSpacing(10);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(20, 20, 20, 20);
        calendarWidget = new QCalendarWidget(centralwidget);
        calendarWidget->setObjectName("calendarWidget");
        calendarWidget->setMaximumSize(QSize(16777215, 280));

        verticalLayout->addWidget(calendarWidget);

        labelDate = new QLabel(centralwidget);
        labelDate->setObjectName("labelDate");
        QFont font;
        font.setBold(true);
        labelDate->setFont(font);

        verticalLayout->addWidget(labelDate);

        labelMood = new QLabel(centralwidget);
        labelMood->setObjectName("labelMood");

        verticalLayout->addWidget(labelMood);

        textEditPreview = new QTextEdit(centralwidget);
        textEditPreview->setObjectName("textEditPreview");
        textEditPreview->setReadOnly(true);

        verticalLayout->addWidget(textEditPreview);


        horizontalLayout->addLayout(verticalLayout);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1100, 22));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);
        mainToolBar = new QToolBar(MainWindow);
        mainToolBar->setObjectName("mainToolBar");
        mainToolBar->setMovable(false);
        mainToolBar->setToolButtonStyle(Qt::ToolButtonStyle::ToolButtonTextBesideIcon);
        MainWindow->addToolBar(Qt::ToolBarArea::TopToolBarArea, mainToolBar);

        mainToolBar->addAction(actionNewEntry);
        mainToolBar->addAction(actionShowAll);
        mainToolBar->addSeparator();
        mainToolBar->addAction(actionExportJSON);
        mainToolBar->addAction(actionImportJSON);
        mainToolBar->addSeparator();
        mainToolBar->addAction(actionDeleteEntry);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Personal Diary", nullptr));
        actionNewEntry->setText(QCoreApplication::translate("MainWindow", "New Entry", nullptr));
#if QT_CONFIG(tooltip)
        actionNewEntry->setToolTip(QCoreApplication::translate("MainWindow", "Create a new diary entry", nullptr));
#endif // QT_CONFIG(tooltip)
        actionDeleteEntry->setText(QCoreApplication::translate("MainWindow", "Delete", nullptr));
#if QT_CONFIG(tooltip)
        actionDeleteEntry->setToolTip(QCoreApplication::translate("MainWindow", "Delete selected entry", nullptr));
#endif // QT_CONFIG(tooltip)
        actionShowAll->setText(QCoreApplication::translate("MainWindow", "Show All Entries", nullptr));
#if QT_CONFIG(tooltip)
        actionShowAll->setToolTip(QCoreApplication::translate("MainWindow", "Reset filters and show everything", nullptr));
#endif // QT_CONFIG(tooltip)
        actionExportJSON->setText(QCoreApplication::translate("MainWindow", "Export JSON", nullptr));
#if QT_CONFIG(tooltip)
        actionExportJSON->setToolTip(QCoreApplication::translate("MainWindow", "Save all entries to a JSON file", nullptr));
#endif // QT_CONFIG(tooltip)
        actionImportJSON->setText(QCoreApplication::translate("MainWindow", "Import JSON", nullptr));
#if QT_CONFIG(tooltip)
        actionImportJSON->setToolTip(QCoreApplication::translate("MainWindow", "Load entries from a JSON file", nullptr));
#endif // QT_CONFIG(tooltip)
        labelDate->setText(QCoreApplication::translate("MainWindow", "Date: -", nullptr));
        labelMood->setText(QCoreApplication::translate("MainWindow", "Mood: -", nullptr));
        textEditPreview->setPlaceholderText(QCoreApplication::translate("MainWindow", "Select an entry from the list or calendar...", nullptr));
        mainToolBar->setWindowTitle(QCoreApplication::translate("MainWindow", "Main Toolbar", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
