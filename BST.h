#pragma once
#include <iostream>
#include <unordered_map>
#include <vector>
#include <stack>
#include "Post.h"
using namespace std;

class BSTNode
{
public:
	Post data;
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
	unordered_map<string, BSTNode*> id_map;
	bool use_recursion;

	BST(BSTNode* r = NULL)
	{
		root = r;
		use_recursion = false;
	}

	//////////////////////////////////////////////
	//          Post Related FUNCTIONS          //
	//////////////////////////////////////////////

	bool addPost(const string& postid, const long long& timestamp, const int& score)
	{
		if (id_map.find(postid) != id_map.end())
		{
			cout << "ERROR: Post ID " << postid << " already exists!" << endl;
			return false;
		}

		Post p(postid, timestamp, score);
		BSTNode* newNode = insertIterative(root, p);
		id_map[postid] = newNode;
		return true;
	}

	bool likePost(const string& postid)
	{
		auto it = id_map.find(postid);
		if (it == id_map.end())
		{
			cout << "ERROR: Post ID " << postid << " not found!" << endl;
			return false;
		}
		it->second->data.score += 1;
		return true;
	}

	bool deletePost(const string& postid)
	{
		auto it = id_map.find(postid);
		if (it == id_map.end())
		{
			cout << "ERROR: Post ID " << postid << " not found!" << endl;
			return false;
		}

		BSTNode* node = it->second;
		long long timestamp = node->data.timestamp;
		remove(root, timestamp, postid);
		id_map.erase(postid);
		return true;
	}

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

		helper_getMostPopular(curr->left, most_pop);
		helper_getMostPopular(curr->right, most_pop);
	}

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

		helper_getMostRecent(curr->right, most_rec, k);

		if (k > 0)
		{
			most_rec.push_back(curr->data);
			--k;
		}

		if (k > 0)
			helper_getMostRecent(curr->left, most_rec, k);
	}

	BSTNode* searchPost(const long long& timestamp, const string& postid)
	{
		if (id_map.find(postid) == id_map.end())	// if id not found
		{
			cout << "ERROR: Post ID " << postid << " not found!" << endl;
			return NULL;
		}
		return find(root, timestamp, postid);	// Searching post by timestamp as well to test the actual search time
	}

	//////////////////////////////////////////////
	//          BST FUNCTIONS (OPTIMIZED)       //
	//////////////////////////////////////////////

	int getHeight()
	{
		return height(root);
	}

	int height(BSTNode* root)
	{
		if (!root)
			return -1;

		int l = height(root->left);
		int r = height(root->right);
		return (r > l) ? r + 1 : l + 1;
	}

	BSTNode* insertIterative(BSTNode*& root, const Post& p)
	{
		if (!root)
		{
			root = new BSTNode(p);
			return root;
		}

		BSTNode* curr = root;
		while (true)
		{
			if (p.timestamp < curr->data.timestamp)
			{
				// Go left
				if (curr->left == nullptr)
				{
					curr->left = new BSTNode(p);
					return curr->left;
				}
				curr = curr->left;
			}
			else
			{
				// Go right (includes equal timestamps - always go right)
				if (curr->right == nullptr)
				{
					curr->right = new BSTNode(p);
					return curr->right;
				}
				curr = curr->right;
			}
		}
	}

	BSTNode* insertRecursive(BSTNode*& root, Post& p)
	{
		if (!root)
		{
			root = new BSTNode(p);
			return root;
		}
		if (p.timestamp < root->data.timestamp)
			return insertRecursive(root->left, p);
		else
			return insertRecursive(root->right, p);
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
			// Two children: find in-order successor
			temp = root->right;
			while (temp && temp->left)
				temp = temp->left;

			root->data = temp->data;
			id_map[root->data.postid] = root;
			remove(root->right, temp->data.timestamp, temp->data.postid);
		}
	}

	void remove(BSTNode*& root, const long long& key, const string& id)
	{
		if (!root)
			return;

		// Using ID to identify exact node (timestamps may be duplicate)
		if (root->data.timestamp == key && root->data.postid == id)
		{
			make_del(root);
		}
		else if (key < root->data.timestamp)
		{
			remove(root->left, key, id);
		}
		else
		{
			remove(root->right, key, id);
		}
	}

	BSTNode* find(BSTNode* root, const long long& key, const string& id)
	{
		if (!root)
			return NULL;

		if (root->data.timestamp == key && root->data.postid == id)
			return root;

		if (key < root->data.timestamp)
			return find(root->left, key, id);
		else
			return find(root->right, key, id);
	}

	/*
	void preorder(BSTNode* root)
	{
		if (!root)
			return;

		cout << root->data.postid << "  ";
		preorder(root->left);
		preorder(root->right);
	}

	void printpre()
	{
		cout << endl;
		preorder(root);
		cout << endl;
	}


	void printInorderRecursive(BSTNode* root)
	{
		if (!root)
			return;

		if (root->left)
			printInorderRecursive(root->left);
		cout << root->data.postid << "  ";
		if (root->right)
			printInorderRecursive(root->right);
	}
	void printin()
	{
		cout << endl;
		if (use_recursion == 1)
			printInorderRecursive(root);
		cout << endl;
	}
	*/

	~BST()
	{
		while (root)
			remove(root, root->data.timestamp, root->data.postid);
	}
};