#include "post.h"

Post::Post(){
	messageId_=0;
	ownerId_=0;
	likes_=0;
	message_="";
}

Post::Post(int messageId, int ownerId, std::string message, int likes, int privacy){
	messageId_=messageId;
	ownerId_=ownerId;
	message_=message;
	likes_=likes;
    privacy_=privacy;
}

std::string Post::toString(){
	return message_+" Liked by "+std::to_string(likes_)+" people.";
}

IncomingPost::IncomingPost(){
	author_="";
	isPublic_=true;
}

IncomingPost::IncomingPost(int messageId, int ownerId, std::string message, int likes, bool isPublic, std::string author, int privacy):Post(messageId, ownerId, message, likes, privacy){
	author_=author;
	isPublic_=isPublic;
}

std::string IncomingPost::toString(){
	std::string text=author_+" wrote";
	if(!isPublic_)text+="(private)";
	text+=":"+Post::toString();
	return text;
}
