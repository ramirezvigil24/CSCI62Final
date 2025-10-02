
#ifndef NETWORK_H
#define NETWORK_H

#include "user.h"
#include <vector>
#include <queue>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <map>


class Network {
public:
	//pre: none
	//post: an empty network object is created
	Network();

	//pre: none
	//post: if id is valid a pointer to the corresponding user is returned
	//if no user with the given id exists a null pointer is returned
	User* getUser(int id);

	//pre: valid pointer to a user object is passed
	//post: user object is added to the vector of users
	void addUser(User* newUser);

	//pre: parameters are in the format "firstName lastName"
	//post: If both strings are valid names for users in the network then
	//0 is returned and they are connected as friends, if either are invalid 
	//or s1==s2 then -1 is returned
	int addConnection(std::string s1, std::string s2);

	//pre: parameters are in the format "firstName lastName"
	//post: If both strings are valid names for users in the network then
	//0 is returned and they are deleted as friends, if either are invalid then -1 is returned
	int deleteConnection(std::string s1, std::string s2);

	//pre: accepts string in format "firstName lastName"
	//post: Returns corresponding id for that user or -1 if user does not exist
	int getId(std::string name);

	//pre: accepts name of the file to read users from
	//post: users are loaded into the vector of users and 0 is returned 
	//if the file is read successfully, -1 otherwise
	int readUsers(const char* fname);

	//pre: fname is the name of a file to write to 
	//post: 0 is returned if the file is successfully written to with the 
	//Users in the network, -1 on failure 
	int writeUsers(const char* fname);

	//pre: none
	//post: returns number of users in the network
	int numUsers();

	//pre: from and to are valid connected users in the network
	//post: if from and to are connected then a vector of the nodes marking the 
	//shortest path between them is returned
	std::vector<int> shortestPath(int from, int to);

	//pre: from should be the index of a user in the network
	//post: returns a vector of ids along the path from user from to user to and sets
	//parameter "to" to the index of the user at the distance, if no user
	//is found then an empty vector is returned and to is set to -1
	std::vector<int> distanceUser(int from, int& to, int distance);

	//pre: none
	//post:score is set to the highest number of friends in common with the user who
	//and a vector of users with that score are returned, if no suggestions exist then an empty vector
	//is returned and score is set to 0
	std::vector<int> suggestFriends(int who, int& score);

	//pre: none
	//post: returns a list of the connected components in the network,
	//where each index is a list of the user ids making up that component
	std::vector<std::vector<int> > groups();

	//pre: ownerId is the id of a valid user in the network
	//post: a post with the supplied specifications is created and added to the message list
	//of the specified user in the network
    void addPost(int ownerId, std::string message, int likes, bool isIncoming, std::string authorName, bool isPublic, int privacy);

	//pre: ownerId is the id of a valid user in the network
	//post:returns a string that holds up to the most recent howMany posts with each
	//post string separated by two newline characers from newest to oldest. showOnlyPublic
	//determines if private IncomingPosts are included or not
    std::string getPostsString(int ownerId, int howMany, bool showOnlyPublic, int viewer);

	//pre: fname is a properly formatted .txt file 
	//post: if the file cannot be opened -1 is returned, else the posts in the file
	//are added to their appropiate users and 0 is returned
	int readPosts(char* fname);

	//pre: none
	//post: if the file cannot be opened -1 is returned, else all the posts
	//in the network are uniformly formatted and written into the file fname
	int writePosts(char* fname);

    //pre: owner and viewer are both ids of valid users in the network
    //post: True is returned if viewer can see the item with the given security(0-everyone, 1-friends of friends, 2-direct friends), False otherwise
    bool isVisible(int owner, int viewer, int security);


private:
	std::vector<User*> users_;

	int messageCount_;

	//pre: name is a string in the format "firstName lastName"
	//post: a pointer to the user with the given name is returned,
	//nullptr if not found
	User* findByName(std::string name);

	//pre: none
	//post: returns vector with all indexes of val, empty vector if not found
	std::vector<int> getIndexes(const std::vector<int>& vals, int val);

	//pre: from should be the index of a user in the network
	//post: returns a vector of ids of users at the given distance
	//from user at id from
	std::vector<int> allAtDistance(int from, int distance);

	//pre: none
	//post: id of the next unvisited user is returned, -1 if all have been visited
	int unexplored(const std::vector<int>& visited);

	//pre: current is a valid index in the vector users_
	//post: groupIds has the neighbors of current added to it
	void buildGroup(int current, std::vector<int>& visited, std::vector<int>& groupIds);

	//pre: a and b are both pointers to well constructed Post objects
	//post: true is returned if a<b, false otherwise
	static bool compPostPointer(Post* a, Post* b);
};

#endif
