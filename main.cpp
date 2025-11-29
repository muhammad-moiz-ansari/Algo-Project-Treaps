#include <iostream>
#include <chrono>
#include <windows.h> // Required for SetConsoleOutputCP
#include "BST.h"
#include "Treap.h"
#include "File_Parser.h"
#include "Timer.h"
using namespace std;
using namespace std::chrono;

#define MAX_LIMIT 5000000
#define LARGE_LIMIT 1000000	// Min required for project testing
#define MED_LIMIT 200000
#define SMALL_LIMIT 50000
#define TREE_TESTING 100

int scan_limit = MAX_LIMIT;
int scan_option = 2;
/*
--- Scan Options ---
1. MAX_LIMIT
2. LARGE_LIMIT
3. MED_LIMIT
4. SMALL_LIMIT
5. TREE_TESTING 

*/
int selectFileMenu()
{
	return 0;
}

int main()
{
	SetConsoleOutputCP(65001);
	cout << "=================================================================\n"
			"|     REDDIT FEED ANALYTICS: BST vs TREAP PERFORMANCE STUDY     |\n"
			"|===============================================================|\n"
			"|                                                               |\n"
			"|     Dataset: Pushshift Reddit 2019                            |\n"
			"|                                                               |\n"
			"=================================================================\n\n\n";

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
		scan_limit = LARGE_LIMIT;
	else if (scan_option == 3)
		scan_limit = MED_LIMIT;
	else if (scan_option == 4)
		scan_limit = SMALL_LIMIT;
	else //if (scan_option == 4)
		scan_limit = TREE_TESTING;

	
	/////////////////////////////////////////////////////////
	// CSV Scanning
	{
		BST bst1;
		{	
			Timer t1("BST - CSV Scan");
			//parseCSV<BST>(posts, bst1, csvfilepath, scan_limit);
			
		}
		Timer t1a("BST - CSV Inorder Print");
		cout << "----- BST Inorder Print (CSV) -----" << endl;
		//bst1.printin();
	}

	// ZST Scanning
	{
		BST bst2;
		{

			Timer t2("BST - ZST Scan");
			//parseRedditZST<BST>(posts, bst2, zstfilepath, scan_limit);
			
		}
		Timer t2a("BST - ZST Inorder Print");
		cout << "----- BST Inorder Print (ZST) -----" << endl;
		//bst2.printin();
	}
	

	/////////////////////////////////////////////////////////
	// CSV Scanning
	{
		Treap treap1;
		{

			Timer t3("Treap - CSV Scan");
			parseCSV<Treap>(posts, treap1, csvfilepath, scan_limit);

		}
		Timer t3a("Treap - CSV Inorder Print");
		cout << "----- Treap Inorder Print (CSV) -----" << endl;
		//treap1.printin();
	}
	

	// ZST Scanning
	{
		Treap treap2;
		{
			Timer t4("Treap - ZST Scan");
			parseRedditZST<Treap>(posts, treap2, zstfilepath, scan_limit);
			//double t4 = t4.stop();
		}
		Timer t4a("Treap - ZST Inorder Print");
		cout << "----- Treap Inorder Print (ZST) -----" << endl;
		//treap2.printin();
	}
	/////////////////////////////////////////////////////////
	//cout << "Treap - ZST Scan took: " << t4 << " ms [" << t4 / 1000.0 << " sec]" << endl;
	

	if (!posts.empty() && 0)
		for (int i = 0; i < scan_limit; ++i)
		{
			//cout << posts[i].postid << " | " << posts[i].score << " | " << posts[i].timestamp << endl;
		}

	return 0;
}