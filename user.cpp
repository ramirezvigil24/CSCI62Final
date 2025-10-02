#include "user.h"

User::User() {
	id_=0;
	name_="";
	year_=0;
	zip_=0;
	friends_=std::set<int>();
}

User::User(int id, std::string name, int year, int zip, std::set<int> friends, std::set<int> blocked, int privacy){
	id_=id;
	name_=name;
	year_=year;
	zip_=zip;
	friends_=friends;
    blocked_=blocked;
    privacy_=privacy;
}

int User::getId(){
	return id_;
}

std::string User::getName(){
	return name_;
}

int User::getYear(){
	return year_;
}

int User::getZip(){
	return zip_;
}

std::set<int>& User::getFriends(){
	return friends_;
}

int User::getPriv(){
    return privacy_;
}

void User::setPriv(int val){
    privacy_=val;
}

std::set<int>& User::getBlocked(){
    return blocked_;
}

void User::addFriend(int id){
	friends_.insert(id);
}

void User::addBlocked(int id){
    blocked_.insert(id);
}


void User::deleteFriend(int id){
	friends_.erase(id);
}

void User::deleteBlocked(int id){
    blocked_.erase(id);
}


void User::addPost(Post* newPost){
	messages_.push_back(newPost);
}


std::vector<Post*> User::getPosts(){
	return messages_;
}


std::string User::getPostsString(int howMany, bool showOnlyPublic, int clearance){
	std::string text="";
	if(howMany>messages_.size()) howMany=messages_.size();
    int i=messages_.size()-1;

    /*
    for(int i=howMany-1; i>=0; --i){//loop backwards to put the newest posts first
        if((!showOnlyPublic || messages_[i]->getIsPublic()) && messages_[i]->getPriv()<=clearance){
			text+=messages_[i]->toString()+"\n\n";
		}
    }*/

    while(howMany>0 && i>=0){
        if((!showOnlyPublic || messages_[i]->getIsPublic()) && messages_[i]->getPriv()<=clearance){
            text+=messages_[i]->toString()+"\n\n";
        }
        --i;
    }

	return text;
}













