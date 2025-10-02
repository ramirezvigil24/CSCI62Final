#ifndef SOCIALNETWORKWINDOW_H
#define SOCIALNETWORKWINDOW_H

#include <QMainWindow>
#include "network.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class SocialNetworkWindow;
}
QT_END_NAMESPACE

class SocialNetworkWindow : public QMainWindow
{
    Q_OBJECT

public:
    SocialNetworkWindow(QWidget *parent = nullptr);
    ~SocialNetworkWindow();



private:
    Ui::SocialNetworkWindow *ui;
    Network net;
    User* loggedIn;
    User* displayUser;

    //pre: none
    //post:Sets all appropiate screen elements to visible or invisible
    void display();

    //pre: none
    //post: Checks if name entered into login box is a valid user, if so moves to profile page, else displays an error messge
    void checkName();

    //pre: a friend is selected from the friend table
    //post: goes to the profile page of selected friend, closes current page
    void goToFriend(int r, int c);

    //pre: loggedIn points to a valid User object, not nullptr
    //post:the friends table is fully filled in with the logged in users friends
    void fillTable();

    //pre: loggedIn points to a valid User object, not nullptr
    //post:the 5 most recent posts are written to recentPostsLabel
    void showPosts();

    //pre: loggedIn points to a valid User object, not nullptr
    //post:the display page is changed to the profile of the logged in user
    void goHome();

    //pre: loggedIn points to a valid User object, not nullptr
    //post:the suggsested friends table is fully filled in with the logged in users friend suggestions
    void fillSug();

    //pre: a suggested friend is selected from the friendSug table
    //post: the selected suggested friend is added as a friend
    void addSug(int r, int c);

    //pre: displayUser and loggedIn are different users
    //post: the displayed user is added as a friend
    void addFriend();

    //pre: displayUser and loggedIn are valid users
    //post: the entered text is made into a post on the displayUser's page
    void makePost();

    //pre: displayUser and loggedIn are different users
    //post: displayUser is added to loggedIn's block list and the screen is returned to the profile of the loggedIn user
    void block();

    //pre: loggedIn points to a valid User object, not nullptr
    //post:the blocked  table is fully filled in with the logged in users block list
    void fillBlocked();

    //pre:  a blocked user is selected from the blocked table
    //post: the blocked user is removed from LoggedIn's blocked list
    void unBlock(int r, int c);

    //pre: loggedIn is a valid user
    //post: the privacy variable for loggedIn is changed and the users.txt file is updated
    void setPrivacy();


};
#endif // SOCIALNETWORKWINDOW_H
