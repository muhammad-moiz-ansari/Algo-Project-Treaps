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
	bool addPost(const string& postid, const long long& timestamp, const int& score)
	{
		Post p(postid, timestamp, score);
		id_map[postid] = insert(root, p);
		return true;
	}

	// Increase the like count; does not affect structure.
	bool likePost(const string& postid)
	{
		auto it = id_map.find(postid);
		if (it == id_map.end())	// if id not found
		{
			cout << "ERROR: Post ID " << postid << " not found!" << endl;
			return false;
		}

		// Hashmap key in it->first and value in it->second
		TreapNode* node = it->second;
		node->data.score += 1;

		// Re-Heapify
		reheapify(root, node->data.timestamp);

		// Refind the post liked, maybe the node has changed
		id_map[postid] = find(root, node->data.timestamp);

		return true;
	}

	//Remove a post by ID
	bool deletePost(const string postid)
	{
		auto it = id_map.find(postid);
		if (it == id_map.end())	// if id not found
		{
			cout << "ERROR: Post ID " << postid << " not found!" << endl;
			return false;
		}

		// Hashmap key in it->first and value in it->second
		TreapNode* node = it->second;
		long long timestamp = node->data.timestamp;

		pushDown(root, timestamp);
		removeNode(root, timestamp);

		id_map.erase(postid);
		return true;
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

	void reheapify(TreapNode*& curr, const long long& timestamp)
	{
		if (!curr || curr->data.timestamp == timestamp)
			return;
		if (timestamp < curr->data.timestamp)
		{
			reheapify(curr->left, timestamp);
			if (curr->left && curr->left->data.score > curr->data.score)
				rightRotation(curr);
		}
		else
		{
			reheapify(curr->right, timestamp);
			if (curr->right && curr->right->data.score > curr->data.score)
				leftRotation(curr);
		}
	}

	// For deletion
	void pushDown(TreapNode*& curr, const long long& timestamp)
	{
		if (!curr)
			return;

		if (curr->data.timestamp == timestamp)
		{
			if (!curr->left && !curr->right)	//Leafnode
				return;

			// Rotating with child with higher priority (Bring higher priority child upper)
			if (!curr->left)	// Null will have lower priority
			{
				leftRotation(curr);
				pushDown(curr->left, timestamp);
			}
			else if (!curr->right)
			{
				rightRotation(curr);
				pushDown(curr->right, timestamp);
			}
			else
			{
				if (curr->left->data.score >= curr->right->data.score)
				{
					rightRotation(curr);
					pushDown(curr->right, timestamp);
				}
				else
				{
					leftRotation(curr);
					pushDown(curr->left, timestamp);
				}
			}

		}
		else if (timestamp < curr->data.timestamp)
			pushDown(curr->left, timestamp);
		else
			pushDown(curr->right, timestamp);
	}

	// For deletion
	void removeNode(TreapNode*& curr, const long long& timestamp)
	{
		if (!curr)
			return;
		if (curr->data.timestamp == timestamp)
		{
			delete curr;
			curr = NULL;
			return;
		}
		else if (timestamp < curr->data.timestamp)
			removeNode(curr->left, timestamp);
		else
			removeNode(curr->right, timestamp);
	}

	TreapNode* insert(TreapNode*& root, Post& p)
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

	void remove(const long long& key, TreapNode*& root)
	{
		// will impement if needed
	}

	void deleteTree(TreapNode* node)
	{
		if (!node)
			return;

		deleteTree(node->left);
		deleteTree(node->right);
		delete node;
	}

	TreapNode* find(TreapNode*& root, const long long& key)
	{
		if (!root || root->data.timestamp == key)
			return root;
		else if (key < root->data.timestamp)
			return find(root->left, key);
		else
			return find(root->right, key);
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
	~Treap()
	{
		deleteTree(root);
		root = NULL;
		id_map.clear();
	}
};