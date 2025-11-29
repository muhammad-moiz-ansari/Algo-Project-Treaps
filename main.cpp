#include <iostream>
#include <chrono>
#include <windows.h>
#include "BST.h"
#include "Treap.h"
#include "File_Parser.h"
#include "Timer.h"
#include "Menu.h"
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

///////////////////////////////////////////
double total_bst_make = 0.0, total_bst_add = 0.0, total_bst_like = 0.0, total_bst_delete = 0.0, total_bst_getmostpopular = 0.0, total_bst_getmostrecent;
double total_treap_make = 0.0, total_treap_add = 0.0, total_treap_like = 0.0, total_treap_delete = 0.0, total_treap_getmostpopular = 0.0, total_treap_getmostrecent;

long long getCurrentTimestamp() 
{
	return duration_cast<seconds>(system_clock::now().time_since_epoch()).count();
}

void waitForUser()
{
	cout << "Press enter to continue...";
	cin.ignore(1000, '\n');
	cin.get();
}


// 1. ADD POST
template<typename T>
bool addPostUI(T* tree, const string& postid, const long long& timestamp, const int& score)
{
	if (!tree) 
	{ 
		cout << "Error: Tree not initialized!\n";
		return;
	}

	bool success = tree->addPost(postid, timestamp, score); 
	if (success)
		cout << "Success! Post added at timestamp: " << timestamp << endl;
	else
		cout << "Post addition failed!\n";
	return success;
}

// 2. LIKE POST
template<typename T>
bool likePostUI(T* tree, const string& postid)
{
	if (!tree) {
		cout << "Error: Tree not initialized!\n";
		return;
	}

	bool success = tree->likePost(postid);
	if (success)
		cout << "Score incremented!\n\n";
	else
		cout << "Score increment failed!\n";
	return success;
}

// 3. DELETE POST
template<typename T>
bool deletePostUI(T* tree, const string& postid)  
{
	if (!tree) {
		cout << "Error: Tree not initialized!\n";
		return;
	}

	bool success = tree->deletePost(postid);  
	if (success)
		cout << "Post removed!\n" << endl;
	else
		cout << "Post removal failed!\n";
	return success;
}

// 4. GET MOST POPULAR
template<typename T>
void getMostPopularUI(T* tree)  
{
	if (!tree) {
		cout << "Error: Tree not initialized!\n";
		return;
	}

	cout << "\n--- Most Popular Post (Highest Score) ---\n";

	auto* node = tree->getMostPopular();  

	if (node) {
		cout << "ID: " << node->data.postid << endl;
		cout << "Score: " << node->data.score << endl;
		cout << "Timestamp: " << node->data.timestamp << endl;
	}
	else
		cout << "The tree is empty." << endl;
}

// 5. GET MOST RECENT
template<typename T>
void getMostRecentUI(T* tree, const int& k)  
{
	if (!tree) {
		cout << "Error: Tree not initialized!\n";
		return;
	}

	vector<Post> results = tree->getMostRecent(k);
	cout << "\nResult Count: " << results.size() << endl;
	cout << "--------------------------------------\n";
	for (const auto& p : results)
	{
		cout << "[ID: " << p.postid
			<< "] [Time: " << p.timestamp
			<< "] [Score: " << p.score << "]" << endl;
	}
	cout << "--------------------------------------\n";
}


int main()
{
	string dataset_path = "dataset/";
	string zstfilename = "default_set.tgz";
	string zstfilepath = dataset_path + zstfilename;
	string csvfilename = "reddit_subset.csv";
	string csvfilepath = dataset_path + csvfilename;
	string emptyfilepath = dataset_path + "empty_set.csv";
	string filepath = emptyfilepath;
	int dataset_option = 0, menu_choice = 1;
	bool isBST = false, isTreap = false, isNewBst = false, isNewTreap = false;
	BST* bst = NULL, newBst=NULL;
	Treap* treap = NULL, newTreap = NULL;

	Menu::printHeader();

	//////////////////////////////////////////////////////
	//                                                  //
	//          Choosing dataset scanning size          //
	//                                                  //
	//////////////////////////////////////////////////////
	scan_option = Menu::selectDatasetSize();
	if(scan_option == 0)
		return 0;

	// Choosing scan limit
	if (scan_option == 1)
		scan_limit = MAX_LIMIT;
	else if (scan_option == 2)
		scan_limit = LARGE_LIMIT;
	else if (scan_option == 3)
		scan_limit = MED_LIMIT;
	else if (scan_option == 4)
		scan_limit = SMALL_LIMIT;
	else
		scan_limit = TREE_TESTING;

	////////////////////////////////////////////////////////
	dataset_option = Menu::selectDataset();
	if (dataset_option == 0)
		return 0;
	else if (dataset_option == 1)
	{
		// TGZ Format
		filepath = zstfilepath;
	}
	else if (dataset_option == 2)
	{
		// CSV Format
		filepath = csvfilepath;
	}
	else
	{
		// For new tree
		filepath = emptyfilepath;
	}
	
	/////////////////////////////////////////////////////////
	//Menu::selectTrees(isBST, isTreap);
	//if(!isBST && !isTreap)
	//	return 0;
	isBST = true;
	isTreap = true;

	while (menu_choice != 0)
	{
		Menu::printHeader();
		menu_choice = Menu::displayMainMenu();
		if (menu_choice == 1)
		{
			if (isTreap)
			{
				if (!treap)
				{
					Timer t_treap_make("Treap - Make Treap");
					treap = new Treap();
					if (dataset_option == 1)
						parseZST<Treap>(*treap, filepath, scan_limit);
					else if (dataset_option == 2)
						parseCSV<Treap>(*treap, filepath, scan_limit);
					else
						treap = new Treap();
					total_treap_make += t_treap_make.stop();
				}
				else
				{
					cout << "Treap already made!\n";
				}
				waitForUser();
			}

		}
		else if (menu_choice == 2)
		{
			if (isBST)
			{
				if (!bst)
				{
					Timer t_bst_make("BST - Make BST");
					bst = new BST();
					if (dataset_option == 1)
						parseZST<BST>(*bst, filepath, scan_limit);
					else if (dataset_option == 2)
						parseCSV<BST>(*bst, filepath, scan_limit);
					else
						bst = new BST();
					total_bst_make += t_bst_make.stop();
				}
				else
				{
					cout << "BST already made!\n";
				}
				waitForUser();
			}
		}
		else if (menu_choice >= 3 && menu_choice <= 5)	// Treap System
		{
			if((menu_choice == 3 || menu_choice == 5) && !isTreap)
			{
				cout << "Error: Treap not implemented!\n";
				waitForUser();
				continue;
			}
			if ((menu_choice == 4 || menu_choice == 5) && !isBST)
			{
				cout << "Error: BST not implemented!\n";
				waitForUser();
				continue;
			}

			int post_option = 1;
			while (post_option != 0)
			{
				Menu::printHeader();
				cout << "Operating on ";
				if (menu_choice == 3)
					cout << "Treap System\n";
				else if (menu_choice == 4)
					cout << "BST System\n";
				else
					cout << "Both Treap & BST System\n";
				post_option = Menu::displayPostMenu();
				if (post_option == 1)
				{
					string postid;
					int score;
					cout << "\n--- Add New Post ---\n";
					cout << "Enter Post ID: ";
					cin >> postid;
					cout << "Enter Initial Score: ";
					cin >> score;

					long long timestamp = getCurrentTimestamp();
					if (menu_choice == 3 || menu_choice == 5) {
						cout << "\n   (Treap) ";
						Timer t_treap_add("Treap - Add Post");
						if (addPostUI(treap, postid, timestamp, score))
							total_treap_add += t_treap_add.stop();
						else
							t_treap_add.stop();
					}
					if (menu_choice == 4 || menu_choice == 5) {
						cout << "\n   (BST)   ";
						Timer t_bst_add("BST - Add Post");
						if (addPostUI(bst, postid, timestamp, score))
							total_bst_add += t_bst_add.stop();
						else
							t_bst_add.stop();
					}
					waitForUser();
				}
				// OPTION 2: LIKE POST
				else if (post_option == 2)
				{
					string postid;
					cout << "\n--- Like a Post ---\n";
					cout << "Enter Post ID to like: ";
					cin >> postid;

					if (menu_choice == 3 || menu_choice == 5) {
						cout << "\n   (Treap) ";
						Timer t_treap_like("Treap - Like Post");
						if(likePostUI(treap, postid))
							total_treap_like += t_treap_like.stop();
						else
							t_treap_like.stop();
					}
					if (menu_choice == 4 || menu_choice == 5) {
						cout << "\n   (BST)   ";
						Timer t_bst_like("BST - Like Post");
						if(likePostUI(bst, postid))
							total_bst_like += t_bst_like.stop();
						else
							t_bst_like.stop();
					}
					waitForUser();
				}
				// OPTION 3: DELETE POST
				else if (post_option == 3)
				{
					string postid;
					cout << "\n--- Delete a Post ---\n";
					cout << "Enter Post ID to delete: ";
					cin >> postid;

					if (menu_choice == 3 || menu_choice == 5) {
						cout << "\n   (Treap) ";
						Timer t_treap_delete("Treap - Delete Post");
						if(deletePostUI(treap, postid))
							total_treap_delete += t_treap_delete.stop();
						else
							t_treap_delete.stop();
					}
					if (menu_choice == 4 || menu_choice == 5) {
						cout << "\n   (BST)   ";
						Timer t_bst_delete("BST - Delete Post");
						if (deletePostUI(bst, postid))
							total_bst_delete += t_bst_delete.stop();
						else
							t_bst_delete.stop();
					}
					waitForUser();
				}
				// OPTION 4: GET MOST POPULAR
				else if (post_option == 4)
				{
					if (menu_choice == 3 || menu_choice == 5) {
						cout << "\n   (Treap) ";
						Timer t_treap_getmostpopular("Treap - Get Most Popular Post");
						getMostPopularUI(treap);
						total_treap_getmostpopular += t_treap_getmostpopular.stop();
					}
					if (menu_choice == 4 || menu_choice == 5) {
						cout << "\n   (BST)   ";
						Timer t_bst_getmostpopular("BST - Get Most Popular Post");
						getMostPopularUI(bst);
						total_bst_getmostpopular += t_bst_getmostpopular.stop();
					}
					waitForUser();
				}
				// OPTION 5: GET RECENT POSTS
				else if (post_option == 5)
				{
					int k;
					cout << "\n--- Get Recent Posts ---\n";
					cout << "How many recent posts to fetch? ";
					cin >> k;

					if (menu_choice == 3 || menu_choice == 5) {
						cout << "\n   (Treap)   ";
						Timer t_treap_getmostrecent("Treap - Get Most Recent Posts");
						getMostRecentUI(treap, k);
						total_treap_getmostrecent += t_treap_getmostrecent.stop();
					}
					if (menu_choice == 4 || menu_choice == 5) {
						cout << "\n   (BST)   ";
						Timer t_bst_getmostrecent("BST - Get Most Recent Posts");
						getMostRecentUI(bst, k);
						total_bst_getmostrecent += t_bst_getmostrecent.stop();
					}
					waitForUser();
				}
			}
		}
		else if (menu_choice == 6)	// Comparison Analysis
		{
			Menu::printComparisonAnalysis(
				(scan_limit <= MAX_LIMIT) ? scan_limit : (isBST && bst ? bst->id_map.size() : (isTreap && treap ? treap->id_map.size() : 0)),
				total_bst_make, total_bst_add, total_bst_like,
				total_bst_delete, total_bst_getmostpopular, total_bst_getmostrecent,
				total_treap_make, total_treap_add, total_treap_like,
				total_treap_delete, total_treap_getmostpopular, total_treap_getmostrecent
			);
			waitForUser();
		}
		else if (menu_choice == 7)
		{

			waitForUser();
		}
	}

	
	

	/*
	/////////////////////////////////////////////////////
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
			parseCSV<Treap>(treap1, csvfilepath, scan_limit);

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
			parseZST<Treap>(treap2, zstfilepath, scan_limit);
			//double t4 = t4.stop();
		}
		Timer t4a("Treap - ZST Inorder Print");
		cout << "----- Treap Inorder Print (ZST) -----" << endl;
		//treap2.printin();
	}
	/////////////////////////////////////////////////////////
	//cout << "Treap - ZST Scan took: " << t4 << " ms [" << t4 / 1000.0 << " sec]" << endl;
	

	//if (!posts.empty() && 0)
	//	for (int i = 0; i < scan_limit; ++i)
	//	{
	//		//cout << posts[i].postid << " | " << posts[i].score << " | " << posts[i].timestamp << endl;
	//	}
	*/

	return 0;
}