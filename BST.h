#pragma once
#include <iostream>
#include <unordered_map>
#include <vector>
#include <stack>
#include "Post.h"
using namespace std;
#define USE_RECURSION 0		// Change to 1 if use recursion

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
	bool addPost(const string& postid, const long long& timestamp, const int& score)
	{
		if (id_map.find(postid) != id_map.end())	// if id found
		{
			cout << "ERROR: Post ID " << postid << " already exists!" << endl;
			return false;
		}

		Post p(postid, timestamp, score);
		BSTNode* newNode = nullptr;
		if (USE_RECURSION == 1)
			newNode = insertRecursive(root, p);
		else
			newNode = insertIterative(root, p);

		id_map[postid] = newNode;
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
		it->second->data.score += 1;
		return true;
	}

	//Remove a post by ID
	bool deletePost(const string& postid)
	{
		auto it = id_map.find(postid);
		if (it == id_map.end())	// if id not found
		{
			cout << "ERROR: Post ID " << postid << " not found!" << endl;
			return false;
		}

		// Hashmap key in it->first and value in it->second
		BSTNode* node = it->second;
		long long timestamp = node->data.timestamp;

		remove(root, timestamp, postid);
		id_map.erase(postid);
		return true;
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

		if (r > l)
			return r + 1;
		else
			return l + 1;
	}

	// Composite Key Comparison
	bool isLess(long long tsA, string idA, long long tsB, string idB) {
		if (tsA != tsB) return tsA < tsB;
		return idA < idB; // Break ties with ID
	}

	BSTNode* insertRecursive(BSTNode*& root, Post& p)
	{
		if (!root)
		{
			root = new BSTNode(p);
			return root;
		}
		if (isLess(p.timestamp, p.postid, root->data.timestamp, root->data.postid))
			return insertRecursive(root->left, p);
		else
			return insertRecursive(root->right, p);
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
			if (isLess(p.timestamp, p.postid, curr->data.timestamp, curr->data.postid))
			{
				// Left
				if (curr->left == nullptr)
				{
					curr->left = new BSTNode(p);
					return curr->left;
				}
				curr = curr->left;
			}
			else
			{
				// Right or Equal
				if (curr->right == nullptr)
				{
					curr->right = new BSTNode(p);
					return curr->right;
				}
				curr = curr->right;
			}
		}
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

			root->data = temp->data;
			id_map[root->data.postid] = root;
			remove(root->right, temp->data.timestamp, temp->data.postid);
		}
	}

	void remove(BSTNode*& root, const long long& key, const string& id)
	{
		if (!root) 
			return;

		if (root->data.timestamp == key && root->data.postid == id)
			make_del(root);
		else if (isLess(key, id, root->data.timestamp, root->data.postid))
			remove(root->left, key, id);
		else
			remove(root->right, key, id);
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
		if (USE_RECURSION == 1)
			printInorderRecursive(root);
		else
			printInOrderIterative();
		cout << endl;
	}

	// Iterative Inorder Print
	void printInOrderIterative() {
		if (!root) return;

		stack<BSTNode*> s;
		BSTNode* curr = root;

		while (curr != nullptr || !s.empty()) {
			// 1. Reach the leftmost node of the current Node
			while (curr != nullptr) {
				s.push(curr);
				curr = curr->left;
			}

			// 2. Current must be NULL at this point
			curr = s.top();
			s.pop();

			// 3. Print the node
			cout << curr->data.postid << " ";

			// 4. Visit the right subtree
			curr = curr->right;
		}
		cout << endl;
	}

	~BST()
	{
		while (root)
			remove(root, root->data.timestamp, root->data.postid);
	}
};