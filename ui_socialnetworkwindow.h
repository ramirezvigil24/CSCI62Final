/********************************************************************************
** Form generated from reading UI file 'socialnetworkwindow.ui'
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
#include <QtWidgets/QSlider>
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
    QSlider *postSlider;
    QSlider *pageSlider;
    QPushButton *blockButton;
    QLabel *privacyLabel;
    QLabel *privacyLabel2;
    QTableWidget *blockTable;
    QLabel *blockListLabel;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *SocialNetworkWindow)
    {
        if (SocialNetworkWindow->objectName().isEmpty())
            SocialNetworkWindow->setObjectName("SocialNetworkWindow");
        SocialNetworkWindow->resize(800, 600);
        centralwidget = new QWidget(SocialNetworkWindow);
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
        friendsTable->setGeometry(QRect(50, 280, 161, 221));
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
        friendSugTable->setGeometry(QRect(600, 280, 161, 111));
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
        postButton->setGeometry(QRect(340, 380, 101, 32));
        postSlider = new QSlider(centralwidget);
        postSlider->setObjectName("postSlider");
        postSlider->setGeometry(QRect(310, 350, 160, 25));
        postSlider->setMaximum(2);
        postSlider->setOrientation(Qt::Orientation::Horizontal);
        pageSlider = new QSlider(centralwidget);
        pageSlider->setObjectName("pageSlider");
        pageSlider->setGeometry(QRect(610, 40, 160, 25));
        pageSlider->setMaximum(2);
        pageSlider->setOrientation(Qt::Orientation::Horizontal);
        blockButton = new QPushButton(centralwidget);
        blockButton->setObjectName("blockButton");
        blockButton->setGeometry(QRect(650, 40, 101, 32));
        privacyLabel = new QLabel(centralwidget);
        privacyLabel->setObjectName("privacyLabel");
        privacyLabel->setGeometry(QRect(310, 330, 171, 16));
        privacyLabel2 = new QLabel(centralwidget);
        privacyLabel2->setObjectName("privacyLabel2");
        privacyLabel2->setGeometry(QRect(610, 20, 171, 16));
        blockTable = new QTableWidget(centralwidget);
        blockTable->setObjectName("blockTable");
        blockTable->setGeometry(QRect(600, 420, 161, 81));
        blockListLabel = new QLabel(centralwidget);
        blockListLabel->setObjectName("blockListLabel");
        blockListLabel->setGeometry(QRect(650, 400, 51, 16));
        SocialNetworkWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(SocialNetworkWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 24));
        SocialNetworkWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(SocialNetworkWindow);
        statusbar->setObjectName("statusbar");
        SocialNetworkWindow->setStatusBar(statusbar);

        retranslateUi(SocialNetworkWindow);

        QMetaObject::connectSlotsByName(SocialNetworkWindow);
    } // setupUi

    void retranslateUi(QMainWindow *SocialNetworkWindow)
    {
        SocialNetworkWindow->setWindowTitle(QCoreApplication::translate("SocialNetworkWindow", "SocialNetUI", nullptr));
        promptLabel->setText(QCoreApplication::translate("SocialNetworkWindow", "Enter your name", nullptr));
        loginButton->setText(QCoreApplication::translate("SocialNetworkWindow", "Login", nullptr));
        errorLabel->setText(QCoreApplication::translate("SocialNetworkWindow", "<html><head/><body><p><span style=\" color:#ff1400;\">Invalid user, enter a new name</span></p></body></html>", nullptr));
        profileLabel->setText(QCoreApplication::translate("SocialNetworkWindow", "<html><head/><body><p><span style=\" font-size:18pt;\">My Profile</span></p></body></html>", nullptr));
        friendListLabel->setText(QCoreApplication::translate("SocialNetworkWindow", "Friends", nullptr));
        recentPostsLabel->setText(QCoreApplication::translate("SocialNetworkWindow", "<html><head/><body><p align=\"justify\">Recent Posts</p></body></html>", nullptr));
        returnButton->setText(QCoreApplication::translate("SocialNetworkWindow", "Return to your profile", nullptr));
        recentLabel->setText(QCoreApplication::translate("SocialNetworkWindow", "Recent Posts", nullptr));
        friendSugLabel->setText(QCoreApplication::translate("SocialNetworkWindow", "Friend Suggestions", nullptr));
        addButton->setText(QCoreApplication::translate("SocialNetworkWindow", "Add Friend", nullptr));
        postButton->setText(QCoreApplication::translate("SocialNetworkWindow", "Add Post", nullptr));
        blockButton->setText(QCoreApplication::translate("SocialNetworkWindow", "Block", nullptr));
        privacyLabel->setText(QCoreApplication::translate("SocialNetworkWindow", "Public                         Private", nullptr));
        privacyLabel2->setText(QCoreApplication::translate("SocialNetworkWindow", "Public                         Private", nullptr));
        blockListLabel->setText(QCoreApplication::translate("SocialNetworkWindow", "Blocked", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SocialNetworkWindow: public Ui_SocialNetworkWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SOCIALNETWORKWINDOW_H
