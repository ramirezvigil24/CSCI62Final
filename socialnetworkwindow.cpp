#include "socialnetworkwindow.h"
#include "ui_socialnetworkwindow.h"
#include <string>


SocialNetworkWindow::SocialNetworkWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::SocialNetworkWindow)
{
    ui->setupUi(this);

    net.readUsers((char*)"users.txt");
    net.readPosts((char*)"posts.txt");

    loggedIn=nullptr;

    display();

    connect(ui->loginButton, &QPushButton::clicked, this, &SocialNetworkWindow::checkName);
    connect(ui->returnButton, &QPushButton::clicked, this, &SocialNetworkWindow::goHome);
    connect(ui->addButton, &QPushButton::clicked, this, &SocialNetworkWindow::addFriend);
    connect(ui->postButton, &QPushButton::clicked, this, &SocialNetworkWindow::makePost);


    connect(ui->friendsTable, &QTableWidget::cellClicked, this, &SocialNetworkWindow::goToFriend);
    connect(ui->friendSugTable, &QTableWidget::cellClicked, this, &SocialNetworkWindow::addSug);

    connect(ui->blockButton, &QPushButton::clicked, this, &SocialNetworkWindow::block);
    connect(ui->blockTable, &QTableWidget::cellClicked, this, &SocialNetworkWindow::unBlock);

    connect(ui->pageSlider, &QSlider::valueChanged, this, &SocialNetworkWindow::setPrivacy);

}

SocialNetworkWindow::~SocialNetworkWindow()
{
    delete ui;
}


void SocialNetworkWindow::display(){
    //set all elements to invisible
    ui->errorLabel->setVisible(false);
    ui->loginButton->setVisible(false);
    ui->promptLabel->setVisible(false);
    ui->nameBox->setVisible(false);

    ui->returnButton->setVisible(false);

    ui->profileLabel->setVisible(false);
    ui->friendListLabel->setVisible(false);
    ui->friendsTable->setVisible(false);
    ui->recentPostsLabel->setVisible(false);
    ui->recentLabel->setVisible(false);
    ui->postSlider->setVisible(false);
    ui->pageSlider->setVisible(false);
    ui->privacyLabel->setVisible(false);
    ui->privacyLabel2->setVisible(false);
    ui->blockListLabel->setVisible(false);
    ui->blockTable->setVisible(false);


    ui->friendSugTable->setVisible(false);
    ui->friendSugLabel->setVisible(false);

    ui->addButton->setVisible(false);
    ui->postButton->setVisible(false);
    ui->postEdit->setVisible(false);
    ui->blockButton->setVisible(false);



    if(loggedIn==nullptr){ //set login elements to visible
        ui->errorLabel->setVisible(false);
        ui->loginButton->setVisible(true);
        ui->promptLabel->setVisible(true);
        ui->nameBox->setVisible(true);

    }
    else if (displayUser==loggedIn){ //set personal profile to visible
        ui->profileLabel->setVisible(true);
        ui->friendListLabel->setVisible(true);
        ui->friendsTable->setVisible(true);
        ui->recentPostsLabel->setVisible(true);
        ui->recentLabel->setVisible(true);
        ui->friendSugTable->setVisible(true);
        ui->friendSugLabel->setVisible(true);
        ui->postButton->setVisible(true);
        ui->postEdit->setVisible(true);
        ui->postSlider->setVisible(true);
        ui->pageSlider->setVisible(true);
        ui->privacyLabel->setVisible(true);
        ui->privacyLabel2->setVisible(true);
        ui->blockListLabel->setVisible(true);
        ui->blockTable->setVisible(true);

    }
    else{//on a different user's page
        ui->profileLabel->setVisible(true);
        ui->recentPostsLabel->setVisible(true);
        ui->recentLabel->setVisible(true);
        ui->returnButton->setVisible(true);
        ui->addButton->setVisible(true);
        ui->postButton->setVisible(true);
        ui->postEdit->setVisible(true);
        ui->blockButton->setVisible(true);
        ui->postSlider->setVisible(true);
        ui->privacyLabel->setVisible(true);

        int security=displayUser->getPriv();
        if(net.isVisible(displayUser->getId(), loggedIn->getId(), security)){
            ui->friendListLabel->setVisible(true);
            ui->friendsTable->setVisible(true);
        }
    }
}

void SocialNetworkWindow::checkName(){
    int id=net.getId(ui->nameBox->toPlainText().QString::toStdString());
    if(id==-1){
        ui->errorLabel->setVisible(true);

    }
    else {
        ui->errorLabel->setVisible(false);
        loggedIn=net.getUser(id);
        displayUser=loggedIn;
        ui->profileLabel->setText(QString::fromStdString("My Profile"));
        ui->pageSlider->setValue(loggedIn->getPriv());

        fillSug();
        fillBlocked();
        fillTable();
        showPosts();
        display();
    }
}

void SocialNetworkWindow::goToFriend(int r, int c){
    QString name=ui->friendsTable->item(r, c)->text();
    displayUser=net.getUser(net.getId(name.QString::toStdString()));
    ui->profileLabel->setText(QString::fromStdString(displayUser->getName()+"'s Profile"));
    fillTable();
    showPosts();
    display();
}

void SocialNetworkWindow::fillTable(){
    ui->friendsTable->setColumnCount(1);
    ui->friendsTable->setRowCount((displayUser->getFriends()).size());
    std::set<int> myBlocked=loggedIn->getBlocked();
    std::set<int>palBlocked;

    int i=0;
    for(auto pal:displayUser->getFriends()){
        palBlocked=net.getUser(pal)->getBlocked();
        if((myBlocked.find(pal)==myBlocked.end()) && (palBlocked.find(loggedIn->getId())==palBlocked.end()) ){ //pal is not blocked by the loggedIn user and loggedIn is not blocked by pal
            QTableWidgetItem *spot = new QTableWidgetItem((QString::fromStdString(net.getUser(pal)->getName())));
            ui->friendsTable->setItem(i, 0, spot);
            i++;
        }
    }
}

void SocialNetworkWindow::showPosts(){
    bool showAll=(loggedIn==displayUser);
    std::string posts=net.getPostsString(displayUser->getId(), 5, showAll, loggedIn->getId());
    ui->recentPostsLabel->setText(QString::fromStdString(posts));
}

void SocialNetworkWindow::goHome(){
    displayUser=loggedIn;
    ui->profileLabel->setText(QString::fromStdString("My Profile"));
    fillTable();
    showPosts();
    display();
}

void SocialNetworkWindow::fillSug(){
    int score=4;
    std::vector<int> suggs= net.suggestFriends(loggedIn->getId(), score);
    ui->friendSugTable->setColumnCount(1);
    ui->friendSugTable->setRowCount(suggs.size());
    int i=0;
    for(auto pal:suggs){
        QTableWidgetItem *spot = new QTableWidgetItem((QString::fromStdString(net.getUser(pal)->getName())));
        ui->friendSugTable->setItem(i, 0, spot);
        i++;
    }
}

void SocialNetworkWindow::addSug(int r, int c){
    QString name=ui->friendSugTable->item(r, c)->text();
    net.addConnection(name.QString::toStdString(), loggedIn->getName());
    net.writeUsers("users.txt");
    fillTable();
    fillSug();
}

void SocialNetworkWindow::addFriend(){
    net.addConnection(displayUser->getName(), loggedIn->getName());
    net.writeUsers("users.txt");
    fillTable();
    fillSug();
}

void SocialNetworkWindow::makePost(){
    bool incoming= (displayUser!=loggedIn);
    std::string message=ui->postEdit->toPlainText().QString::toStdString();
    int postPrivacy=ui->postSlider->value();
    net.addPost(displayUser->getId(), message, 0, incoming, loggedIn->getName(),true, postPrivacy);
    net.writePosts("posts.txt");
    showPosts();
}

void SocialNetworkWindow::block(){
    loggedIn->addBlocked(displayUser->getId());
    loggedIn->deleteFriend(displayUser->getId());
    net.writeUsers("users.txt");
    fillBlocked();
    fillTable();
    goHome();
}

void SocialNetworkWindow::fillBlocked(){
    std::set<int> enemies= loggedIn->getBlocked();
    ui->blockTable->setColumnCount(1);
    ui->blockTable->setRowCount(enemies.size());
    int i=0;
    for(auto enemy:enemies){
        QTableWidgetItem *spot = new QTableWidgetItem((QString::fromStdString(net.getUser(enemy)->getName())));
        ui->blockTable->setItem(i, 0, spot);
        i++;
    }
}

void SocialNetworkWindow::unBlock(int r, int c){
    QString name=ui->blockTable->item(r, c)->text();
    loggedIn->deleteBlocked(net.getId(name.QString::toStdString()));
    net.writeUsers("users.txt");
    fillBlocked();
    fillSug();
}

void SocialNetworkWindow::setPrivacy(){
    int val=ui->pageSlider->value();
    loggedIn->setPriv(val);
    net.writeUsers("users.txt");
}
