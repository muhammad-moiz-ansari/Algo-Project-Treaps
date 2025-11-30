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
	int rotation_count;
	Treap(TreapNode* r = NULL)
	{
		root = r;
		rotation_count = 0;
	}

	//////////////////////////////////////////////
	//                                          //
	//          Post Related FUNCTIONS          //
	//                                          //
	//////////////////////////////////////////////

	// Insert a post into Treap, ordered by Timestamp.
	bool addPost(const string& postid, const long long& timestamp, const int& score)
	{
		if (id_map.find(postid) != id_map.end())	// if id found
		{
			cout << "ERROR: Post ID " << postid << " already exists!" << endl;
			return false;
		}

		Post p(postid, timestamp, score);
		//root = insert(root, p);
		//id_map[postid] = find(root, timestamp, postid);
		TreapNode* inserted = insert(root, p);
		id_map[postid] = inserted;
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
		reheapify(root, node->data.timestamp, postid);

		// Refind the post liked, maybe the node has changed
		id_map[postid] = find(root, node->data.timestamp, postid);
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

		pushDown(root, timestamp, postid);
		removeNode(root, timestamp, postid);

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

		//if (curr->right)
			helper_getMostRecent(curr->right, most_rec, k);
		if (k > 0)
		{
			most_rec.push_back(curr->data);
			--k;
		}
		//if (curr->left && k > 0)
			helper_getMostRecent(curr->left, most_rec, k);
	}

	// Search for a post by (timestamp, postid)
	TreapNode* searchPost(const long long& timestamp, const string& postid)
	{
		if (id_map.find(postid) == id_map.end())	// if id not found
		{
			cout << "ERROR: Post ID " << postid << " not found!" << endl;
			return NULL;
		}
		return find(root, timestamp, postid);	// Searching post by timestamp as well to test the actual search time
	}

	///////////////////////////////////////
	//                                   //
	//          Treap FUNCTIONS          //
	//                                   //
	///////////////////////////////////////

	int getHeight()
	{
		return height(root);
	}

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
		rotation_count++;
		TreapNode* K = root->right;
		root->right = K->left;
		K->left = root;
		root = K;
	}

	void rightRotation(TreapNode*& root)
	{
		rotation_count++;
		TreapNode* K = root->left;
		root->left = K->right;
		K->right = root;
		root = K;
	}

	void resetRotationCount() 
	{ rotation_count = 0; }

	// Composite Key Comparison
	// Returns true if A comes BEFORE B
	inline bool isLess(long long tsA, const string& idA, long long tsB, const string& idB)
	{
		if (tsA != tsB)
			return tsA < tsB;
		return idA < idB;
	}

	void reheapify(TreapNode*& curr, const long long& timestamp, const string& postid)
	{
		if (!curr)
			return;
		if (curr->data.timestamp == timestamp && curr->data.postid == postid)
			return;
		if (isLess(timestamp, postid, curr->data.timestamp, curr->data.postid))
		{
			reheapify(curr->left, timestamp, postid);
			if (curr->left && curr->left->data.score > curr->data.score)
				rightRotation(curr);
		}
		else
		{
			reheapify(curr->right, timestamp, postid);
			if (curr->right && curr->right->data.score > curr->data.score)
				leftRotation(curr);
		}
	}

	// For deletion
	void pushDown(TreapNode*& curr, const long long& timestamp, const string& postid)
	{
		if (!curr)
			return;

		if (curr->data.timestamp == timestamp && curr->data.postid == postid)
		{
			if (!curr->left && !curr->right)	//Leafnode
				return;

			// Rotating with child with higher priority (Bring higher priority child upper)
			if (!curr->left) 	// Null will have lower priority
			{
				leftRotation(curr);
				pushDown(curr->left, timestamp, postid); // Recurse on new position
			}
			else if (!curr->right)
			{
				rightRotation(curr);
				pushDown(curr->right, timestamp, postid);
			}
			else
			{
				// Rotate towards higher priority child
				if (curr->left->data.score >= curr->right->data.score) {
					rightRotation(curr);
					pushDown(curr->right, timestamp, postid);
				}
				else {
					leftRotation(curr);
					pushDown(curr->left, timestamp, postid);
				}
			}
		}
		else if (isLess(timestamp, postid, curr->data.timestamp, curr->data.postid))
			pushDown(curr->left, timestamp, postid);
		else
			pushDown(curr->right, timestamp, postid);
	}

	// For deletion
	void removeNode(TreapNode*& curr, const long long& timestamp, const string& postid)
	{
		if (!curr) 
			return;

		if (curr->data.timestamp == timestamp && curr->data.postid == postid)
		{
			delete curr;
			curr = NULL;
		}
		else if (isLess(timestamp, postid, curr->data.timestamp, curr->data.postid))
			removeNode(curr->left, timestamp, postid);
		else
			removeNode(curr->right, timestamp, postid);
	}

	TreapNode* insert(TreapNode*& root, Post& p)
	{
		if (!root)
		{
			root = new TreapNode(p);
			return root;
		}
		TreapNode* inserted = nullptr;

		// Composite Key Comparison
		if (isLess(p.timestamp, p.postid, root->data.timestamp, root->data.postid))
		{
			inserted = insert(root->left, p);
			if (root->left && root->left->data.score > root->data.score)
				rightRotation(root);
		}
		else
		{
			inserted = insert(root->right, p);
			if (root->right && root->right->data.score > root->data.score)
				leftRotation(root);
		}
		return inserted;
	}

	TreapNode* find(TreapNode* root, const long long& key, const string& id)
	{
		if (!root) 
			return NULL;
		if (root->data.timestamp == key && root->data.postid == id) 
			return root;

		if (isLess(key, id, root->data.timestamp, root->data.postid))
			return find(root->left, key, id);
		else
			return find(root->right, key, id);
	}

	void deleteTree(TreapNode* node)
	{
		if (!node)
			return;

		deleteTree(node->left);
		deleteTree(node->right);
		delete node;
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