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
int scan_option = 4;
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
	BST bst;
	Treap treap;

	// Choosing scan limit
	if (scan_option == 1)
		scan_limit = MAX_LIMIT;
	else if (scan_option == 2)
		scan_limit = MED_LIMIT;
	else if (scan_option == 3)
		scan_limit = SMALL_LIMIT;
	else //if (scan_option == 4)
		scan_limit = TREE_TESTING;

	// CSV Scanning
	{
		Timer t1("CSV Scan");
		parseCSV(posts, bst, csvfilepath, scan_limit);
	}
	cout << "----- BST Inorder Print (CSV) -----" << endl;
	bst.printin();

	BST bst2;	// New BST for ZST scanning
	// ZST Scanning
	{
		Timer t2("ZST Scan");
		parseRedditZST(posts, bst2, zstfilepath, scan_limit);
	}
	cout << "----- BST Inorder Print (ZST) -----" << endl;
	bst2.printin();


	if (!posts.empty())
		for (int i = 0; i < scan_limit; ++i)
		{
			//cout << posts[i].postid << " | " << posts[i].score << " | " << posts[i].timestamp << endl;
		}
	
  return 0;
}