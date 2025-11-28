#pragma once
#include <iostream>
#include <unordered_map>
#include <vector>
#include "Post.h"
using namespace std;

class BSTNode
{
public:
	Post data;		// Post object -> key is "timestamp"
	BSTNode* left;
	BSTNode* right;
	BSTNode(Post p, BSTNode* l = NULL, BSTNode* r = NULL)
	{
		data = p;
		left = l;
		right = r;
	}
};


class BST
{
public:
	BSTNode* root;
	unordered_map<string, BSTNode*> id_map; // Map used to search posts by ID
	BST(BSTNode* r = NULL)
	{
		root = r;
	}

	//////////////////////////////////////////////
	//                                          //
	//          Post Related FUNCTIONS          //
	//                                          //
	//////////////////////////////////////////////

	// Insert a post into BST, ordered by Timestamp.
	void addPost(const string& postid, const long long& timestamp, const int& score)	
	{
		Post p(postid, timestamp, score);
		id_map[postid] = insert(root, p);
	}

	// Increase the like count; does not affect structure.
	void likePost(const string& postid)	
	{
		id_map[postid]->data.score += 1;
	}

	//Remove a post by ID
	void deletePost(const string& postid)	
	{
		long long timestamp = id_map[postid]->data.timestamp;
		remove(timestamp, root);
		id_map.erase(postid);
	}

	// Traverse the BST to find the post with the highest score count.
	BSTNode* getMostPopular()	
	{
		BSTNode* most_popular = root;
		helper_getMostPopular(root, most_popular);
		return most_popular;
	}

	void helper_getMostPopular(BSTNode* curr, BSTNode*& most_pop)
	{
		if (!curr)
			return;

		if (curr->data.score > most_pop->data.score)
			most_pop = curr;
		if (curr->left)
			helper_getMostPopular(curr->left, most_pop);
		if (curr->right)
			helper_getMostPopular(curr->right, most_pop);
	}

	// Return k - most recent posts(reverse inorder traversal).
	vector<Post> getMostRecent(int k)	
	{
		vector<Post> most_recents;
		helper_getMostRecent(root, most_recents, k);
		return most_recents;
	}

	void helper_getMostRecent(BSTNode* curr, vector<Post>& most_rec, int& k)
	{
		if (!curr || k <= 0)
			return;

		if (curr->right)
			helper_getMostRecent(curr->right, most_rec, k);
		if (k > 0)
		{
			most_rec.push_back(curr->data);
			--k;
		}
		if (curr->left && k > 0)
			helper_getMostRecent(curr->left, most_rec, k);
	}


	/////////////////////////////////////
	//                                 //
	//          BST FUNCTIONS          //
	//                                 //
	/////////////////////////////////////

	BSTNode* insert(BSTNode*& root, Post& p)
	{
		if (!root)
		{
			root = new BSTNode(p);
			return root;
		}
		else if (p.timestamp < root->data.timestamp)
			insert(root->left, p);
		else
			insert(root->right, p);
	}

	void make_del(BSTNode*& root)
	{
		BSTNode* temp = root;
		if (!root->right)
		{
			root = root->left;
			delete temp;
		}
		else if (!root->left)
		{
			root = root->right;
			delete temp;
		}
		else
		{
			temp = root->right;
			while (temp && temp->left)
				temp = temp->left;
			root->data.timestamp = temp->data.timestamp;
			remove(temp->data.timestamp, root->right);
		}
	}

	void remove(const long long& key, BSTNode*& root)
	{
		if (!root)
			return;

		if (key < root->data.timestamp)
			remove(key, root->left);
		else if (key > root->data.timestamp)
			remove(key, root->right);
		else
			make_del(root);
	}

	BSTNode* find(const long long& key, BSTNode*& root)
	{
		if (!root || root->data.timestamp == key)
			return root;
		else if (key < root->data.timestamp)
			find(key, root->left);
		else
			find(key, root->right);
	}

	BSTNode* findByID(const long long& key, BSTNode*& root, const string& id)
	{
		if (!root || root->data.postid == id)
			return root;
		else if (key < root->data.timestamp)
			findByID(key, root->left, id);
		else
			findByID(key, root->right, id);
	}

	void preorder(BSTNode* root)
	{
		if (!root)
			return;

		cout << root->data.postid << "  ";
		if (root->left)
			preorder(root->left);
		if (root->right)
			preorder(root->right);
	}
	void printpre()
	{
		cout << endl;
		preorder(root);
		cout << endl;
	}

	void inorder(BSTNode* root)
	{
		if (!root)
			return;

		if (root->left)
			inorder(root->left);
		cout << root->data.postid << "  ";
		if (root->right)
			inorder(root->right);
	}
	void printin()
	{
		cout << endl;
		inorder(root);
		cout << endl;
	}

	~BST()
	{
		while (root)
			remove(root->data.timestamp, root);
	}
};