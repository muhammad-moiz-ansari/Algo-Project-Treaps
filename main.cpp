#include <iostream>
#include <chrono>
#include "BST.h"
#include "Treap.h"
#include "File_Parser.h"
#include "Timer.h"
using namespace std;
using namespace std::chrono;

#define MAX_LIMIT 5000000
#define MED_LIMIT 1000000	// Min required for project testing
#define SMALL_LIMIT 50000
#define TREE_TESTING 100

int scan_limit = MAX_LIMIT;
int scan_option = 3;
/*
--- Scan Options ---
1. MAX_LIMIT
2. MED_LIMIT
3. SMALL_LIMIT
4. TREE_TESTING
5. 

*/

int main()
{
	string dataset_path = "dataset/";
	string zstfilename = "default_set.tgz";
	string zstfilepath = dataset_path + zstfilename;
	string csvfilename = "small_set.csv";
	string csvfilepath = dataset_path + csvfilename;
	vector<Post> posts;

	// Choosing scan limit
	if (scan_option == 1)
		scan_limit = MAX_LIMIT;
	else if (scan_option == 2)
		scan_limit = MED_LIMIT;
	else if (scan_option == 3)
		scan_limit = SMALL_LIMIT;
	else //if (scan_option == 4)
		scan_limit = TREE_TESTING;

	/////////////////////////////////////////////////////////
	// CSV Scanning
	{
		BST bst1;
		Timer t1("CSV Scan");
		//parseCSV<BST>(posts, bst1, csvfilepath, scan_limit);
		cout << "----- BST Inorder Print (CSV) -----" << endl;
		bst1.printin();
	}
	

	// ZST Scanning
	{
		BST bst2;
		Timer t2("ZST Scan");
		parseRedditZST<BST>(posts, bst2, zstfilepath, scan_limit);
		cout << "----- BST Inorder Print (ZST) -----" << endl;
		bst2.printin();
	}
	

	/////////////////////////////////////////////////////////
	// CSV Scanning
	{
		Treap treap1;
		Timer t3("CSV Scan");
		parseCSV<Treap>(posts, treap1, csvfilepath, scan_limit);
		cout << "----- Treap Inorder Print (CSV) -----" << endl;
		treap1.printin();
	}
	

	// ZST Scanning
	{
		Treap treap2;
		Timer t4("ZST Scan");
		parseRedditZST<Treap>(posts, treap2, zstfilepath, scan_limit);
		cout << "----- Treap Inorder Print (ZST) -----" << endl;
		treap2.printin();
	}
	

	if (!posts.empty())
		for (int i = 0; i < scan_limit; ++i)
		{
			//cout << posts[i].postid << " | " << posts[i].score << " | " << posts[i].timestamp << endl;
		}

	return 0;
}