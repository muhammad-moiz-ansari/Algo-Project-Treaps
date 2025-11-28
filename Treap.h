#pragma once
#include <iostream>
#include <string>
using namespace std;

template <typename T>
class TreapNode
{
public:
	T key;	// key (timestamp)
	int priority;	// Score
	string data;		// Post Info
	TreapNode<T>* left;
	TreapNode<T>* right;
	TreapNode(T k = 0, string d = "", Node<T>* l = NULL, Node<T>* r = NULL)
	{
		key = k;
		data = d;
		left = l;
		right = r;
	}
};

template <typename T>
class Treap
{
public:
	Node<T>* root;
	Treap(Node<T>* r = NULL)
	{
		root = r;
	}

	void insert(T val, Node<T>*& root)
	{
		if (!root)
		{
			root = new Node<T>(val);
			return;
		}
		else if (val < root->val)
			insert(val, root->left);
		else
			insert(val, root->right);
	}
	void insert(T val)
	{
		insert(val, root);
	}

	void make_del(Node<T>*& root)
	{
		Node<T>* temp = root;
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
			root->val = temp->val;
			remove(temp->val, root->right);
		}
	}

	void remove(T val, Node<T>*& root)
	{
		if (!root)
			return;

		if (val < root->val)
			remove(val, root->left);
		else if (val > root->val)
			remove(val, root->right);
		else
			make_del(root);
	}

	Node<T>* find(T val, Node<T>*& root)
	{
		if (!root || root->val == val)
			return root;
		else if (val < root->val)
			find(val, root->left);
		else
			find(val, root->right);
	}

	void preorder(Node<T>* root)
	{
		if (!root)
			return;

		cout << root->val << "  ";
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

	void inorder(Node<T>* root)
	{
		if (!root)
			return;

		if (root->left)
			inorder(root->left);
		cout << root->val << "  ";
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