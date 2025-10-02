/********************************************************************************
** Form generated from reading UI file 'socialnetui.ui'
**
** Created by: Qt User Interface Compiler version 6.9.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SOCIALNETWORKWINDOW_H
#define UI_SOCIALNETWORKWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SocialNetworkWindow
{
public:
    QWidget *centralwidget;
    QLabel *promptLabel;
    QTextEdit *nameBox;
    QPushButton *loginButton;
    QLabel *errorLabel;
    QLabel *profileLabel;
    QTableWidget *friendsTable;
    QLabel *friendListLabel;
    QLabel *recentPostsLabel;
    QPushButton *returnButton;
    QLabel *recentLabel;
    QTableWidget *friendSugTable;
    QLabel *friendSugLabel;
    QPushButton *addButton;
    QTextEdit *postEdit;
    QPushButton *postButton;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *SocialNetUI)
    {
        if (SocialNetUI->objectName().isEmpty())
            SocialNetUI->setObjectName("SocialNetUI");
        SocialNetUI->resize(800, 600);
        centralwidget = new QWidget(SocialNetUI);
        centralwidget->setObjectName("centralwidget");
        promptLabel = new QLabel(centralwidget);
        promptLabel->setObjectName("promptLabel");
        promptLabel->setGeometry(QRect(340, 90, 101, 16));
        nameBox = new QTextEdit(centralwidget);
        nameBox->setObjectName("nameBox");
        nameBox->setGeometry(QRect(310, 110, 161, 41));
        loginButton = new QPushButton(centralwidget);
        loginButton->setObjectName("loginButton");
        loginButton->setGeometry(QRect(340, 170, 101, 32));
        errorLabel = new QLabel(centralwidget);
        errorLabel->setObjectName("errorLabel");
        errorLabel->setGeometry(QRect(300, 150, 191, 20));
        profileLabel = new QLabel(centralwidget);
        profileLabel->setObjectName("profileLabel");
        profileLabel->setGeometry(QRect(40, 10, 281, 31));
        friendsTable = new QTableWidget(centralwidget);
        friendsTable->setObjectName("friendsTable");
        friendsTable->setGeometry(QRect(50, 280, 161, 191));
        friendListLabel = new QLabel(centralwidget);
        friendListLabel->setObjectName("friendListLabel");
        friendListLabel->setGeometry(QRect(100, 260, 51, 16));
        recentPostsLabel = new QLabel(centralwidget);
        recentPostsLabel->setObjectName("recentPostsLabel");
        recentPostsLabel->setGeometry(QRect(40, 70, 1481, 181));
        returnButton = new QPushButton(centralwidget);
        returnButton->setObjectName("returnButton");
        returnButton->setGeometry(QRect(320, 410, 141, 32));
        recentLabel = new QLabel(centralwidget);
        recentLabel->setObjectName("recentLabel");
        recentLabel->setGeometry(QRect(40, 40, 81, 16));
        friendSugTable = new QTableWidget(centralwidget);
        friendSugTable->setObjectName("friendSugTable");
        friendSugTable->setGeometry(QRect(600, 280, 161, 191));
        friendSugLabel = new QLabel(centralwidget);
        friendSugLabel->setObjectName("friendSugLabel");
        friendSugLabel->setGeometry(QRect(620, 260, 121, 20));
        addButton = new QPushButton(centralwidget);
        addButton->setObjectName("addButton");
        addButton->setGeometry(QRect(650, 10, 101, 32));
        postEdit = new QTextEdit(centralwidget);
        postEdit->setObjectName("postEdit");
        postEdit->setGeometry(QRect(280, 270, 231, 51));
        postButton = new QPushButton(centralwidget);
        postButton->setObjectName("postButton");
        postButton->setGeometry(QRect(340, 320, 101, 32));
        SocialNetUI->setCentralWidget(centralwidget);
        menubar = new QMenuBar(SocialNetUI);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 24));
        SocialNetUI->setMenuBar(menubar);
        statusbar = new QStatusBar(SocialNetUI);
        statusbar->setObjectName("statusbar");
        SocialNetUI->setStatusBar(statusbar);

        retranslateUi(SocialNetUI);

        QMetaObject::connectSlotsByName(SocialNetUI);
    } // setupUi

    void retranslateUi(QMainWindow *SocialNetUI)
    {
        SocialNetUI->setWindowTitle(QCoreApplication::translate("SocialNetUI", "SocialNetUI", nullptr));
        promptLabel->setText(QCoreApplication::translate("SocialNetUI", "Enter your name", nullptr));
        loginButton->setText(QCoreApplication::translate("SocialNetUI", "Login", nullptr));
        errorLabel->setText(QCoreApplication::translate("SocialNetUI", "<html><head/><body><p><span style=\" color:#ff1400;\">Invalid user, enter a new name</span></p></body></html>", nullptr));
        profileLabel->setText(QCoreApplication::translate("SocialNetUI", "<html><head/><body><p><span style=\" font-size:18pt;\">My Profile</span></p></body></html>", nullptr));
        friendListLabel->setText(QCoreApplication::translate("SocialNetUI", "Friends", nullptr));
        recentPostsLabel->setText(QCoreApplication::translate("SocialNetUI", "<html><head/><body><p align=\"justify\">Recent Posts</p></body></html>", nullptr));
        returnButton->setText(QCoreApplication::translate("SocialNetUI", "Return to your profile", nullptr));
        recentLabel->setText(QCoreApplication::translate("SocialNetUI", "Recent Posts", nullptr));
        friendSugLabel->setText(QCoreApplication::translate("SocialNetUI", "Friend Suggestions", nullptr));
        addButton->setText(QCoreApplication::translate("SocialNetUI", "Add Friend", nullptr));
        postButton->setText(QCoreApplication::translate("SocialNetUI", "Add Post", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SocialNetUI: public Ui_SocialNetUI {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SOCIALNETUI_H
