
#ifndef USER_H
#define USER_H

#include "post.h"
#include <set>
#include <string>


class User {
public: 
	//pre: none
	//post: a default User object is created 
	User();

	//pre:all parameters are the expected type
	//post: a User object is created with the specified fields
    User(int id, std::string name, int year, int zip, std::set<int> friends, std::set<int> blocked, int privacy=0);

	//pre: none
	//post: the ID of the user is returned
	int getId();

	//pre: none
	//post: the name of the user is returned
	std::string getName();

	//pre: none
	//post: the birth year of the user is returned
	int getYear();

	//pre: none
	//post: the zip code of the user is returned
	int getZip();

	//pre: none
	//post: a reference to the set of the User's friends is returned
	std::set<int>& getFriends();

    //pre: none
    //post: the privacy level of the user is returned
    int getPriv();

    //pre: none
    //post: the privacy level of the user is returned
    void setPriv(int val);

    //pre: none
    //post: a reference to the set of the User's blocked users is returned
    std::set<int>& getBlocked();

	//pre: id is an int
	//post: id is added to the User's set of friends if it isn't already there
	void addFriend(int id);

    //pre: id is an int
    //post: id is added to the User's set of blocked users if it isn't already there
    void addBlocked(int id);

	//pre: id is an int
	//post: id is deleted from the User's set of friends if it is there
	void deleteFriend(int id);

    //pre: id is an int
    //post: id is deleted from the User's set of blocked users if it is there
    void deleteBlocked(int id);

	//pre: none
	//post: parameter newPost is added to the vector messages_
	void addPost(Post* newPost);

	//pre: none
	//post: returns vector of all posts for the user
	std::vector<Post*> getPosts();

	//pre: howMany is greater than or equal to 0
	//post: returns a string that holds up to the most recent howMany posts with each
	//post string separated by two newline characers from newest to oldest. showOnlyPublic
	//determines if private IncomingPosts are included or not
    //based off given clearance rating also determines which posts to show
    std::string getPostsString(int howMany, bool showOnlyPublic, int clearance);


private:
	int id_;
	std::string name_;
	int year_;
	int zip_;
	std::set<int> friends_;
    std::set<int> blocked_;
	std::vector<Post*> messages_;
    int privacy_;
};

#endif
