#ifndef POST_H
#define POST_H

#include <string>


class Post{
public:
	//pre: none
	//post: creates default post object
	Post();

	//pre: none
	//post: creates a post object with the given specifications
    Post(int messageId, int ownerId, std::string message, int likes, int privacy=0);

	//pre: none
	//post: returns a string in the format: "[message_] Liked by [likes_] people."
	virtual std::string toString();

	//pre: none
	//post: returns messageId
	int getMessageId(){return messageId_;}

	//pre: none
	//post: returns ownerId
	int getOwnerId(){return ownerId_;}

    //pre: none
    //post: returns privacy
    int getPriv(){return privacy_;}

	//pre: none
	//post: returns message
	std::string getMessage(){return message_;}

	//pre: none
	//post: returns likes
	int getLikes(){return likes_;}

	//pre: none
	//post: returns an empty string
	virtual std::string getAuthor(){return "";}

	//pre: none
	//post: returns true
	virtual bool getIsPublic(){return true;}

private:
	int messageId_;

	int ownerId_;

	std::string message_;

	int likes_;

    int privacy_;

};


class IncomingPost: public Post{
public:
	//pre: none
	//post: creates a default IncomingPost object
	IncomingPost();

	//pre: none
	//post: creates an IncomingPost object with the given specifications
    IncomingPost(int messageId, int ownerId, std::string message, int likes, bool isPublic, std::string author, int privacy=0);

	//pre: none
	//post: returns a string in the format:"[author_] wrote[private]: [toString]"
	//where author_ is the defined author, toString is the string from the Post toString
	//and private is empty if isPublic_ is true and "(private)" if isPublic_ is false
	std::string toString();

	//pre: none
	//post: returns author
	std::string getAuthor(){return author_;}

	//pre: none
	//post: returns value of isPublic_
	bool getIsPublic(){return isPublic_;}

private:
	std::string author_;

	bool isPublic_;

};



#endif
