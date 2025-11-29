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

//#define MAX_LIMIT 138450000	//5000000
#define MAX_LIMIT 5000000
#define LARGE_LIMIT 1000000	// Min required for project testing
#define MED_LIMIT 200000
#define SMALL_LIMIT 50000
#define TREE_TESTING 100

long int scan_limit = MAX_LIMIT;
int scan_option = 4;
/*
--- Scan Options ---
1. MAX_LIMIT
2. LARGE_LIMIT
3. MED_LIMIT
4. SMALL_LIMIT
5. TREE_TESTING 
*/

///////////////////////////////////////////
double total_bst_make = 0.0, total_bst_add = 0.0, total_bst_like = 0.0, total_bst_delete = 0.0, total_bst_getmostpopular = 0.0, total_bst_getmostrecent = 0.0, total_bst_search_time = 0.0;
double total_treap_make = 0.0, total_treap_add = 0.0, total_treap_like = 0.0, total_treap_delete = 0.0, total_treap_getmostpopular = 0.0, total_treap_getmostrecent = 0.0, total_treap_search_time = 0.0;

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

////////////////////////////////////////////////
//                                            //
//               POST Functions               //
//                                            //
////////////////////////////////////////////////

// 1. ADD POST
template<typename T>
bool addPostUI(T* tree, const string& postid, const long long& timestamp, const int& score)
{
	if (!tree) 
	{ 
		cout << "Error: Tree not initialized!\n";
		return false;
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
		return false;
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
		return false;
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

// 6. SEARCH POST
template<typename T>
bool searchPostUI(T* tree, const string& postid)
{
	if (!tree) 
	{
		cout << "Error: Tree not initialized!\n";
		return false;
	}
	auto it = tree->id_map.find(postid);
	if (it == tree->id_map.end())	// if id not found
	{
		cout << "ERROR: Post ID " << postid << " not found!" << endl;
		return false;
	}
	// Hashmap key in it->first and value in it->second
	auto* node = it->second;
	cout << "\n--- Post Details ---\n";
	cout << "ID: " << node->data.postid << endl;
	cout << "Score: " << node->data.score << endl;
	cout << "Timestamp: " << node->data.timestamp << endl;
	return true;
}

double measureSearchTime(BST& bst, vector<string>& post_ids)
{
	auto start = high_resolution_clock::now();

	for (const string& id : post_ids)
	{
		//bst.find(bst.root, id);  // Assuming you have a find function
	}

	auto end = high_resolution_clock::now();
	return duration_cast<microseconds>(end - start).count() / 1000.0;
}

/////////////////////////////////////////////////
//                                             //
//                  Main Func                  //
//                                             //
/////////////////////////////////////////////////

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
	BST* bst = NULL, newBst=NULL;
	Treap* treap = NULL, newTreap = NULL;

	

	//////////////////////////////////////////////////////
	//                                                  //
	//          Choosing Dataset Scanning Size          //
	//                                                  //
	//////////////////////////////////////////////////////
	scan_option = Menu::selectDatasetSize(MAX_LIMIT, LARGE_LIMIT, MED_LIMIT, SMALL_LIMIT, TREE_TESTING);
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


	//////////////////////////////////////////////////
	//                                              //
	//               Choosing Dataset               //
	//                                              //
	//////////////////////////////////////////////////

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
	
	//////////////////////// Selecting Tree ///////////////////////////
	/*
	Menu::selectTrees(isBST, isTreap);
	if(!isBST && !isTreap)
		return 0;
	*/

	//////////////////////////////////////////////////////
	//                                                  //
	//                     MAIN MENU                    //
	//                                                  //
	//////////////////////////////////////////////////////

	while (menu_choice != 0)
	{
		menu_choice = Menu::displayMainMenu();
		if (menu_choice == 1)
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
		else if (menu_choice == 2)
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
		else if (menu_choice >= 3 && menu_choice <= 5)	// Tree System Operations
		{
			/////////////////////////////////////////////////////
			//                                                 //
			//                 POST Operations                 //
			//                                                 //
			/////////////////////////////////////////////////////

			bool r1 = false, r2 = false;
			if((menu_choice == 3 || menu_choice == 5) && !treap)
			{
				cout << "   Error: Treap not implemented! Do you want to implement tree from scratch? (y/n): ";
				char response;
				cin >> response;

				if (response == 'y' || response == 'Y') 
				{
					// User said Yes -> Proceed
					r1 = true;
				}
				else 
				{
					cout << "   Operation cancelled for Treap.\n";
					if (menu_choice == 3) continue;
				}
			}
			if ((menu_choice == 4 || menu_choice == 5) && !bst)
			{
				cout << "   Error: BST not implemented! Do you want to implement tree from scratch? (y/n): ";
				char response;
				cin >> response;

				if (response == 'y' || response == 'Y') 
				{
					// User said Yes -> Proceed
					r2 = true;
				}
				else 
				{
					cout << "   Operation cancelled for BST.\n";
					if (menu_choice == 4 || !r1 || !r2) 
						continue;
				}
			}

			if (r1 && !bst)
				bst = new BST();
			if (r2 && !treap)
				treap = new Treap();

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
				// OPTION 6: SEARCH POST
				else if (post_option == 6)
				{
					string postid;
					cout << "\n--- Search for a Post ---\n";
					cout << "Enter Post ID to search: ";
					cin >> postid;
					if (menu_choice == 3 || menu_choice == 5) 
					{
						cout << "\n   (Treap) ";
						Timer t_treap_search("Treap - Search Post");
						if(searchPostUI(treap, postid))
							total_treap_search_time += t_treap_search.stop();
						else
							t_treap_search.stop();
					}
					if (menu_choice == 4 || menu_choice == 5) 
					{
						cout << "\n   (BST)   ";
						Timer t_bst_search("BST - Search Post");
						if(searchPostUI(bst, postid))
							total_bst_search_time += t_bst_search.stop();
						else
							t_bst_search.stop();
					}
					waitForUser();
				}
			}
		}
		else if (menu_choice == 6)	// Comparison Analysis
		{
			if(!bst)
			{
				cout << "Error: BST not implemented!\n";
				waitForUser();
				continue;
			}
			if(!treap)
			{
				cout << "Error: Treap not implemented!\n";
				waitForUser();
				continue;
			}
			Menu::printComparisonAnalysis(
				(scan_limit <= MAX_LIMIT) ? scan_limit : (bst ? bst->id_map.size() : (treap ? treap->id_map.size() : 0)),
				total_bst_make, total_bst_add, total_bst_like,
				total_bst_delete, total_bst_getmostpopular, total_bst_getmostrecent,
				total_treap_make, total_treap_add, total_treap_like,
				total_treap_delete, total_treap_getmostpopular, total_treap_getmostrecent,
				bst->getHeight(), treap->getHeight()
			);
			waitForUser();
		}
		else if (menu_choice == 7)
		{
			if (!bst)
			{
				cout << "Error: BST not implemented!\n";
				waitForUser();
				continue;
			}
			if (!treap)
			{
				cout << "Error: Treap not implemented!\n";
				waitForUser();
				continue;
			}
			exportMetricsToCSV(
				(scan_limit <= MAX_LIMIT) ? scan_limit : (bst ? bst->id_map.size() : (treap ? treap->id_map.size() : 0)),
				total_bst_make, total_bst_add, total_bst_like,
				total_bst_delete, total_bst_getmostpopular, total_bst_getmostrecent,
				total_treap_make, total_treap_add, total_treap_like,
				total_treap_delete, total_treap_getmostpopular, total_treap_getmostrecent,
				bst ? bst->height(bst->root) : -1,
				treap ? treap->height(treap->root) : -1,
				treap ? treap->rotation_count : 0,
				total_bst_search_time, total_treap_search_time,
				"performance_metrics.csv"
			);
			waitForUser();
		}
	}

	return 0;
}