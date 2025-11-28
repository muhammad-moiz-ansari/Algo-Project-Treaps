#pragma once
#include <iostream>
#include <unordered_map>
#include <vector>
#include "Post.h"
using namespace std;

class TreapNode
{
public:
	Post data;		// Post object -> key is "timestamp", priority is "score"
	TreapNode* left;
	TreapNode* right;
	TreapNode(Post p, TreapNode* l = NULL, TreapNode* r = NULL)
	{
		data = p;
		left = l;
		right = r;
	}
};


class Treap
{
public:
	TreapNode* root;
	unordered_map<string, TreapNode*> id_map; // Map used to search posts by ID
	Treap(TreapNode* r = NULL)
	{
		root = r;
	}

	//////////////////////////////////////////////
	//                                          //
	//          Post Related FUNCTIONS          //
	//                                          //
	//////////////////////////////////////////////

	// Insert a post into Treap, ordered by Timestamp.
	void addPost(string postid, long long timestamp, int score)
	{
		Post p(postid, timestamp, score);
		id_map[postid] = insert(root, p);
	}

	// Increase the like count; does not affect structure.
	void likePost(string postid)
	{
		id_map[postid]->data.score += 1;
	}

	//Remove a post by ID
	void deletePost(string postid)
	{
		long long timestamp = id_map[postid]->data.timestamp;
		remove(timestamp, root);
		id_map.erase(postid);
	}

	// Return post with highest popularity (maxheap root).
	TreapNode* getMostPopular()
	{
		return root;
	}

	// Return k - most recent posts(reverse inorder traversal).
	vector<Post> getMostRecent(int k)
	{
		vector<Post> most_recents;
		helper_getMostRecent(root, most_recents, k);
		return most_recents;
	}

	void helper_getMostRecent(TreapNode* curr, vector<Post>& most_rec, int& k)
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


	///////////////////////////////////////
	//                                   //
	//          Treap FUNCTIONS          //
	//                                   //
	///////////////////////////////////////

	int height(TreapNode* root)
	{
		if (!root)
			return -1;

		int l = height(root->left);
		int r = height(root->right);

		if (r > l)
			return r + 1;
		else
			return l + 1;
	}

	void leftRotation(TreapNode*& root)
	{
		TreapNode* K = root->right;
		root->right = K->left;
		K->left = root;
		root = K;
	}

	void rightRotation(TreapNode*& root)
	{
		TreapNode* K = root->left;
		root->left = K->right;
		K->right = root;
		root = K;
	}

	TreapNode* insert(TreapNode*& root, Post p)
	{
		if (!root)
		{
			root = new TreapNode(p);
			return root;
		}
		else if (p.timestamp < root->data.timestamp)
		{
			root->left = insert(root->left, p);
			if (root->left && root->left->data.score > root->data.score)
				rightRotation(root);
		}
		else
		{
			root->right = insert(root->right, p);
			if (root->right && root->right->data.score > root->data.score)
				leftRotation(root);
		}
		return root;
	}

	void make_del(TreapNode*& root)
	{
		TreapNode* temp = root;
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

	void remove(long long key, TreapNode*& root)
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

	TreapNode* find(long long key, TreapNode*& root)
	{
		if (!root || root->data.timestamp == key)
			return root;
		else if (key < root->data.timestamp)
			find(key, root->left);
		else
			find(key, root->right);
	}

	TreapNode* findByID(long long key, TreapNode*& root, const string& id)
	{
		if (!root || root->data.postid == id)
			return root;
		else if (key < root->data.timestamp)
			findByID(key, root->left, id);
		else
			findByID(key, root->right, id);
	}

	void preorder(TreapNode* root)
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

	void inorder(TreapNode* root)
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
};