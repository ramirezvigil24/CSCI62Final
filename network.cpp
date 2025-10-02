#include "network.h"

Network::Network(){
	messageCount_=0;
}

User* Network::getUser(int id){
	User* gottenUser=nullptr;
	for(auto member: users_){
		if (member->getId()==id){
			gottenUser=member;
		}
	}
	return gottenUser;
}

void Network::addUser(User* newUser){
	users_.push_back(newUser);
}

int Network::addConnection(std::string s1, std::string s2){
	//attempt at self connection
	if(s1==s2) return -1;

	User* user1=findByName(s1);
	User* user2=findByName(s2);

	//One or both not in the list
	if(user1==nullptr || user2==nullptr) return -1;

	user1->addFriend(user2->getId());
	user2->addFriend(user1->getId());

	return 0;
}

int Network::deleteConnection(std::string s1, std::string s2){
	User* user1=findByName(s1);
	User* user2=findByName(s2);

	//One or both not in the list
	if(user1==nullptr || user2==nullptr) return -1;

	user1->deleteFriend(user2->getId());
	user2->deleteFriend(user1->getId());
	return 0;
}

int Network::getId(std::string name){
	User* member=findByName(name);

	if(member==nullptr) return -1;
	return member->getId();
}

int Network::readUsers(const char* fname){
	int id;
	std::string first;
	std::string last;
	std::string name;
	int year;
	int zip;
	std::set<int> friends;
    std::set<int> blocked;
	std::string friendLine;
    std::string blockLine;
	int pal;
    int enemy;
    int priv;
	int numUsers;

	std::ifstream fileIn(fname);
	if(fileIn.fail())
	{
		return -1;
	}

	fileIn>>numUsers;
	fileIn.ignore();
	for (int i=0; i<numUsers; i++){
		fileIn>>id;

		fileIn>>first;
		fileIn>>last;
		name=first+" "+last;

		fileIn>>year;
		fileIn>>zip;

		fileIn.ignore();//Ignore last newline character 
		getline(fileIn, friendLine);
        std::stringstream friendIn(friendLine);
        while(friendIn>>pal){
			friends.insert(pal);
		}

        fileIn>>priv;
        fileIn.ignore();//Ignore last newline character
        getline(fileIn, blockLine);
        std::stringstream blockIn(blockLine);
        while(blockIn>>enemy){
            blocked.insert(enemy);
        }

        users_.push_back(new User(id, name, year, zip, friends, blocked, priv));
		friends.clear();//clear the temp set of friends
        blocked.clear();//clear the temp set of blocked users
	}

 	fileIn.close();

	return 0;
}

int Network::writeUsers(const char* fname){
	std::ofstream fileOut;
	fileOut.open(fname);

	if(fileOut.fail()){
		return -1;
	}

	std::set<int> tempFriends;
    std::set<int> tempBlocked;
	fileOut<<numUsers()<<std::endl;
	for(User* member:users_){
		fileOut<<member->getId()<<std::endl;
		fileOut<<"\t"<<member->getName()<<std::endl;
		fileOut<<"\t"<<member->getYear()<<std::endl;
		fileOut<<"\t"<<member->getZip()<<std::endl;

		fileOut<<"\t";
		tempFriends=member->getFriends();
		for(int pal:tempFriends){
			fileOut<<pal<<" ";
		}
		fileOut<<"\n";

        fileOut<<"\t"<<member->getPriv()<<std::endl;

        fileOut<<"\t";
        tempBlocked=member->getBlocked();
        for(int enemy:tempBlocked){
            fileOut<<enemy<<" ";
        }
        fileOut<<"\n";

	}
	fileOut.close();

	return 0;
}

int Network::numUsers(){
	return users_.size();
}


std::vector<int> Network::shortestPath(int from, int to){
	std::queue<int> q;
	std::vector<bool> visited(numUsers(), 0);
	std::vector<int> previous(numUsers(), -1);
	std::vector<int> path;
	int current;

	visited[from]=true;
	q.push(from);

	while(q.size()>0){
		current=q.front();
		q.pop();
		for(auto neighbor:getUser(current)->getFriends()){
			if(!visited[neighbor]){
				visited[neighbor]=true;
				q.push(neighbor);
				previous[neighbor]=current;
			}
		}
	}

	current=to;
	while(current!=-1){
		path.push_back(current);
		current=previous[current];
	}
	std::reverse(path.rbegin(), path.rend());
	return path;
}

std::vector<int> Network::distanceUser(int from, int& to, int distance){
	std::vector<int> path;
	to=-1;
	std::queue<int> q;
	std::vector<int> previous(numUsers(), -1);
	std::vector<int> dists(numUsers(),-1);
	int current;

	dists[from]=0;
	q.push(from);

	while(q.size()>0 && dists[q.front()]<distance){
		current=q.front();
		q.pop();
		for(auto neighbor:getUser(current)->getFriends()){
			if(dists[neighbor]<0){
				dists[neighbor]=dists[current]+1;
				q.push(neighbor);
				previous[neighbor]=current;
			}
		}
	}

	std::vector<int> indexes=getIndexes(dists, distance);
	if(indexes.size()>0){
		current=indexes[0];
		to=current;
		int nextVal=current;
		while(nextVal!=-1){
			path.push_back(nextVal);
			nextVal=previous[nextVal];
		}
	std::reverse(path.rbegin(), path.rend());
	}

	return path;
}

std::vector<int> Network::suggestFriends(int who, int& score){
	score=0;
	std::vector<int> sugFriends;
	std::vector<int> possibleFriends=allAtDistance(who,2);
	std::set<int>  myFr=users_[who]->getFriends();
	std::set<int> theirFr;
	std::vector<int> temp;
	std::multimap<int, int> userScores;//stores it in order <score, user_Id>
    std::set<int> whoB=users_[who]->getBlocked();
    std::set<int> possB;

	if (possibleFriends.size()==0) return sugFriends;

	for(auto possible: possibleFriends){
		temp.clear();
        possB=users_[possible]->getBlocked();
        //check that possible is not blocked by who and who is not blocked by possible
        if(whoB.find(possible)==whoB.end() && possB.find(who)==possB.end()){
            theirFr=users_[possible]->getFriends();
            temp.resize(myFr.size()+theirFr.size());
            auto it=std::set_intersection(myFr.begin(), myFr.end(), theirFr.begin(), theirFr.end(),temp.begin());
            temp.resize(it-temp.begin());
            userScores.insert(std::make_pair(temp.size(), possible));
        }
	}

	score=userScores.rbegin()->first;
	auto scoreRange=userScores.equal_range(score);
	for(auto it=scoreRange.first; it!=scoreRange.second; ++it){
		sugFriends.push_back(it->second);
	}
	
	return sugFriends;
}

std::vector<std::vector<int> > Network::groups(){
	std::vector<std::vector<int>> components;
	std::vector<int> visited(numUsers(), 0);
    int next = 0;
    while(next!= -1){
      visited[next] = 1;
      std::vector<int> group;
      group.push_back(next);
      buildGroup(next, visited, group);
      next = unexplored(visited);
      components.push_back(group);
    }
	return components;
}

void Network::addPost(int ownerId, std::string message, int likes, bool isIncoming, std::string authorName, bool isPublic, int privacy){
	if(isIncoming){
        Post* temp=new IncomingPost(messageCount_++, ownerId, message, likes, isPublic, authorName, privacy);
		users_[ownerId]->addPost(temp);
	}
	else{
        Post* temp=new Post(messageCount_++, ownerId, message, likes, privacy);
		users_[ownerId]->addPost(temp);
	}
}


std::string Network::getPostsString(int ownerId, int howMany, bool showOnlyPublic, int viewer){
    int clearance=0;
    if(isVisible(ownerId, viewer, 1)) clearance=1;
    if(isVisible(ownerId, viewer, 2)|| ownerId==viewer) clearance=2;
    return users_[ownerId]->getPostsString(howMany, showOnlyPublic, clearance);
}

int Network::readPosts(char* fname){
	std::ifstream fileIn(fname);
	if(fileIn.fail())
	{
		return -1;
	}

	fileIn>>messageCount_;
	int messId;
	std::string text;
	int ownId;
	int likeCount;
	std::string publicity;
	std::string author;
	bool isPublic;
    int postPriv;

	//Read in Post by Post
	for(int i=0; i<messageCount_; i++){
		fileIn>>messId;
		fileIn.ignore();//Ignore last newline character 
		getline(fileIn, text);
		text.erase(0,1);//remove tab character at start of message
		fileIn>>ownId;
		fileIn>>likeCount;
        fileIn>>postPriv;


		fileIn.ignore();//Ignore last newline character 
		getline(fileIn, publicity);
		getline(fileIn, author);


		if(publicity==""){
            Post* temp= new Post(messId, ownId, text, likeCount, postPriv);
			users_[ownId]->addPost(temp);
		}
		else{
			publicity.erase(0,1);//remove tab character at start of publicity
			author.erase(0,1);//remove tab character at start of author
			isPublic=(publicity=="public");
            Post* temp= new IncomingPost(messId, ownId, text, likeCount, isPublic, author, postPriv);
			users_[ownId]->addPost(temp);
		}
	}

	return 0;
}

int Network::writePosts(char* fname){
	std::ofstream fileOut;
	fileOut.open(fname);

	if(fileOut.fail()){
		return -1;
	}

	//write total message count
	fileOut<<messageCount_<<std::endl;

	//Combine posts into one vector and sort
	std::vector<Post*> allMessages;
	std::vector<Post*> tempMessages;
	for(auto user: users_){
		tempMessages=user->getPosts();
		for(auto message: tempMessages){
			allMessages.push_back(message);
		}
	}
	std::sort(allMessages.begin(), allMessages.end(), Network::compPostPointer);

	//write in messages in order
	for(auto message: allMessages){
		fileOut<<message->getMessageId()<<std::endl;
		fileOut<<"\t"+message->getMessage()<<std::endl;
		fileOut<<"\t"+std::to_string(message->getOwnerId())<<std::endl;
		fileOut<<"\t"+std::to_string(message->getLikes())<<std::endl;
        fileOut<<"\t"+std::to_string(message->getPriv())<<std::endl;
		if(message->getAuthor()==""){
			fileOut<<"\n\n";
		}
		else{
			fileOut<<"\t"<<(message->getIsPublic() ? "public": "private")<<std::endl;
			fileOut<<"\t"<<message->getAuthor()<<std::endl;
		}
	}

	return 0;
}

bool Network::isVisible(int owner, int viewer, int security){
    if(security==0){
        return true;
    }
    else if (security==1){
        return (shortestPath(owner, viewer).size()<=3);
    }
    std::set<int> ownerFriends=getUser(owner)->getFriends();
    return (ownerFriends.find(viewer)!=ownerFriends.end());
}

//***********Private methods*************
User* Network::findByName(std::string name){
	User* foundUser=nullptr;
	for (auto member: users_){
		if (member->getName()==name){
			foundUser=member;
		}
	}
	return foundUser;
}


std::vector<int> Network::getIndexes(const std::vector<int>& vals, int val){
	std::vector<int> indexes;
	for(int i=0; i<vals.size(); i++){
		if(vals[i]==val) indexes.push_back(i);
	}
	return indexes;
}

std::vector<int> Network::allAtDistance(int from, int distance){
	std::vector<int> allAt;
	int to=-1;
	std::queue<int> q;
	std::vector<int> dists(numUsers(),-1);
	int current;

	dists[from]=0;
	q.push(from);

	while(q.size()>0 && dists[q.front()]<distance){
		current=q.front();
		q.pop();
		for(auto neighbor:getUser(current)->getFriends()){
			if(dists[neighbor]<0){
				dists[neighbor]=dists[current]+1;
				q.push(neighbor);
			}
		}
	}

	allAt=getIndexes(dists, distance);
	return allAt;
}

int Network::unexplored(const std::vector<int>& visited){
	for(int i=0; i<visited.size(); i++){
		if(visited[i]==0) return i;
	}
	return -1;
}

void Network::buildGroup(int current, std::vector<int>& visited, std::vector<int>& groupIds){
	for (auto neighbor : users_[current]->getFriends()){
		if(visited[neighbor]==0){
			visited[neighbor] = 1;
	        groupIds.push_back(neighbor);
	        buildGroup(neighbor, visited, groupIds);//check this neighbor's connections
		}
	 }
 }

bool Network::compPostPointer(Post* a, Post* b){
	return (a->getMessageId()<b->getMessageId());
}

