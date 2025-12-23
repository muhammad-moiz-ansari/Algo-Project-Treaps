#pragma once
#include <iostream>
#include <chrono>
#include <windows.h>
#include <fstream>
#include <iomanip>
#include <queue>
#include <cmath>
#include "BST.h"
#include "Treap.h"
using namespace std;
using namespace std::chrono;

class Menu
{
public:
	static void printHeader()
	{
		system("cls");
		cout << "\xC9\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xBB\n"
				"\xBA     REDDIT FEED ANALYTICS: BST vs TREAP PERFORMANCE STUDY     \xBA\n"
				"\xCC\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xB9\n"
				"\xBA                                                               \xBA\n"
				"\xBA                Dataset: Pushshift Reddit 2019                 \xBA\n"
				"\xBA                                                               \xBA\n"
				"\xC8\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xBC\n\n\n";
	}

	static int selectDatasetSize(const long int& xl, const long int& l, const long int& m, const int& s, const int& t)
	{
        printHeader();

        cout << "\xDA"; for (int i = 0; i < 40; i++) cout << "\xC4"; cout << "\xBF\n";
        cout << "\xB3      Select No. of Posts to Scan       \xB3\n";
        cout << "\xC3"; for (int i = 0; i < 40; i++) cout << "\xC4"; cout << "\xB4\n";
        cout << "\xB3 1. Extra Large (" << setw(3) << xl / 1000000 << "M posts)            \xB3\n";
        cout << "\xB3 2. Large       (" << setw(3) << l / 1000000 << "M posts)            \xB3\n";
        cout << "\xB3 3. Medium      (" << setw(3) << m / 1000 << "K posts)            \xB3\n";
        cout << "\xB3 4. Small       (" << setw(3) << s / 1000 << "K posts)            \xB3\n";
        cout << "\xB3 5. Testing     (" << setw(3) << t << " posts)             \xB3\n";
        cout << "\xB3 0. Exit                                \xB3\n";
        cout << "\xC0"; for (int i = 0; i < 40; i++) cout << "\xC4"; cout << "\xD9\n";
        cout << " Enter option (0-5): ";
        
		while(true)
		{
			int option;
			cin >> option;
            cout << endl;
			if (option >= 0 && option <= 5)
				return option;
			else
				cout << "Invalid option! Please enter a number between 0 and 5: ";
		}
	}

	static int selectDataset()
	{
        printHeader();

        cout << "\xDA"; for (int i = 0; i < 40; i++) cout << "\xC4"; cout << "\xBF\n";
        cout << "\xB3       Select the Dataset to Scan       \xB3\n";
        cout << "\xC3"; for (int i = 0; i < 40; i++) cout << "\xC4"; cout << "\xB4\n";
        cout << "\xB3 1. TGZ Format (Compressed)             \xB3\n";
        cout << "\xB3 2. CSV Format (Extracted)              \xB3\n";
        cout << "\xB3 0. Exit                                \xB3\n";
        cout << "\xC0"; for (int i = 0; i < 40; i++) cout << "\xC4"; cout << "\xD9\n";
        cout << " Enter option (0-2): ";
		while (true)
		{
			int option;
			cin >> option;
            cout << endl;
			if (option >= 0 && option <= 2)
				return option;
			else
				cout << "Invalid option! Please enter a number between 0 and 2: ";
		}
	}

	static void selectTrees(bool& isBST, bool& isTreap)
	{
        printHeader();

		if (!isBST || !isTreap)
		{
            // Width = 40
            cout << "\xDA"; for (int i = 0; i < 40; i++) cout << "\xC4"; cout << "\xBF\n";

            cout << "\xB3        Select the Tree to make         \xB3\n";

            cout << "\xC3"; for (int i = 0; i < 40; i++) cout << "\xC4"; cout << "\xB4\n";

            // Option 1: BST
            cout << "\xB3 ";
            if (!isBST)
                cout << left << setw(39) << "1. BST Tree" << "\xB3\n";
            else
                cout << left << setw(39) << "1. BST Tree (Already implemented)" << "\xB3\n";

            // Option 2: Treap
            cout << "\xB3 ";
            if (!isTreap)
                cout << left << setw(39) << "2. Treap Tree" << "\xB3\n";
            else
                cout << left << setw(39) << "2. Treap Tree (Already implemented)" << "\xB3\n";

            // Option 3: Both
            if (!isBST && !isTreap)
                cout << "\xB3 3. Both BST & Treap Tree               \xB3\n";

            // Option 0: Exit
            cout << "\xB3 0. Exit                                \xB3\n";
            cout << "\xC0"; for (int i = 0; i < 40; i++) cout << "\xC4"; cout << "\xD9\n";
            cout << " Enter option (0-3): ";
			
			while (true)
			{
				int option;
				cin >> option;
                cout << endl;
				if (option >= 0 && option <= 3)
				{
					if (option == 1)
					{
						if (!isBST)
						{
							isBST = true;
							return;
						}
						else
							cout << "BST already implemented! Please enter a number 0, 2 or 3: ";
					}
					else if (option == 2)
					{
						if (!isTreap)
						{
							isTreap = true;
							return;
						}
						else
							cout << "Treap already implemented! Please enter a number 0, 1 or 3: ";
					}
					else if (option == 3)
					{
						if (!isBST)
							isBST = true;
						else
							cout << "BST already implemented! Making Treap...";
						if (!isTreap)
							isTreap = true;
						else
							cout << "Treap already implemented! Making BST...";
						return;
					}
				}
				else
					cout << "Invalid option! Please enter a number between 0 and 3: ";
			}
		}
	}

	static int displayMainMenu()
	{
        printHeader();

        cout << "\xC9";
        for (int i = 0; i < 31; i++) cout << "\xCD";
        cout << "\xBB\n";
        cout << "\xBA           MAIN MENU           \xBA\n";
        cout << "\xCC";
        for (int i = 0; i < 31; i++) cout << "\xCD";
        cout << "\xB9\n";
        cout << "\xBA 1. Make Treap                 \xBA\n"
            << "\xBA 2. Make BST                   \xBA\n"
            << "\xBA 3. Run Treap System           \xBA\n"
            << "\xBA 4. Run BST System             \xBA\n"
            << "\xBA 5. Run both BST & Treap       \xBA\n"
            << "\xBA 6. Get Comparison Analysis    \xBA\n"
            << "\xBA 7. Generate Graph             \xBA\n"
            << "\xB3 8. Visualize Trees            \xB3\n"
            << "\xBA 0. Exit                       \xBA\n";
        cout << "\xC8";
        for (int i = 0; i < 31; i++) cout << "\xCD";
        cout << "\xBC\n";
        cout << "  Enter option (0-8): ";
		while (true)
		{
			int option;
			cin >> option;
            cout << endl;
			if (option >= 0 && option <= 8)
				return option;
			else
				cout << "Invalid option! Please enter a number between 0 and 8: ";
		}
	}

	static int displayPostMenu()
	{
        cout << "\xDA";
        for (int i = 0; i < 31; i++) cout << "\xC4";
        cout << "\xBF\n";
        cout << "\xB3     Welcome to Ansarigram     \xB3\n";
        cout << "\xC3";
        for (int i = 0; i < 31; i++) cout << "\xC4";
        cout << "\xB4\n";
        cout << "\xB3 Select an Operation :         \xB3\n"
            << "\xB3 1. Add Post                   \xB3\n"
            << "\xB3 2. Like Post                  \xB3\n"
            << "\xB3 3. Delete Post                \xB3\n"
            << "\xB3 4. Get Most Popular Post      \xB3\n"
            << "\xB3 5. Get K Most Recent Posts    \xB3\n"
            << "\xB3 6. Search Post                \xB3\n"
            << "\xB3 7. Test All Operations        \xB3\n"
            << "\xB3 0. Exit                       \xB3\n";
        cout << "\xC0";
        for (int i = 0; i < 31; i++) cout << "\xC4";
        cout << "\xD9\n";
        cout << "  Enter option (0-7): ";
		while (true)
		{
			int option;
			cin >> option;
            cout << endl;
			if (option >= 0 && option <= 7)
				return option;
			else
				cout << "Invalid option! Please enter a number between 0 and 7: ";
		}
	}

    //////////////////////////////////////////////
    //                                          //
    //          PRINT COMPARISON ANALYSIS       //
    //                                          //
    //////////////////////////////////////////////

    static void printComparisonAnalysis(
        int num_posts,
        double total_bst_make, double total_bst_add, double total_bst_like,
        double total_bst_delete, double total_bst_getmostpopular, double total_bst_getmostrecent,
        double total_treap_make, double total_treap_add, double total_treap_like,
        double total_treap_delete, double total_treap_getmostpopular, double total_treap_getmostrecent,
        int bst_height = -1, int treap_height = -1)
    {
        // Calculate averages
        double avg_bst_add = (num_posts > 0) ? total_bst_add / num_posts : 0.0;
        double avg_bst_like = (num_posts > 0) ? total_bst_like / num_posts : 0.0;
        double avg_bst_delete = (num_posts > 0) ? total_bst_delete / num_posts : 0.0;

        double avg_treap_add = (num_posts > 0) ? total_treap_add / num_posts : 0.0;
        double avg_treap_like = (num_posts > 0) ? total_treap_like / num_posts : 0.0;
        double avg_treap_delete = (num_posts > 0) ? total_treap_delete / num_posts : 0.0;

        // Set precision for output
        cout << fixed << setprecision(4);

        // Header (DOUBLE-LINE BOX)
        cout << "\n\n";
        cout << "\xC9";
        for (int i = 0; i < 65; i++) cout << "\xCD";
        cout << "\xBB\n";

        cout << "\xBA      REDDIT FEED ANALYTICS: BST vs TREAP PERFORMANCE STUDY      \xBA\n";

        cout << "\xCC";
        for (int i = 0; i < 65; i++) cout << "\xCD";
        cout << "\xB9\n";

        cout << "\xBA                                                                 \xBA\n";
        cout << "\xBA     Dataset: Pushshift Reddit 2019                              \xBA\n";
        cout << "\xBA     Posts Processed: " << setw(8) << num_posts <<  "                                  \xBA\n";
        cout << "\xBA                                                                 \xBA\n";

        cout << "\xC8";
        for (int i = 0; i < 65; i++) cout << "\xCD";
        cout << "\xBC\n\n";

        // Construction Time (SINGLE-LINE BOX)
        cout << "\xDA";
        for (int i = 0; i < 65; i++) cout << "\xC4";
        cout << "\xBF\n";

        cout << "\xB3                    CONSTRUCTION TIME (ms)                       \xB3\n";

        cout << "\xC3";
        for (int i = 0; i < 65; i++) cout << "\xC4";
        cout << "\xB4\n";

        cout << "\xB3  BST Tree Build:     " << setw(15) << total_bst_make << " ms                         \xB3\n";
        cout << "\xB3  Treap Tree Build:   " << setw(15) << total_treap_make << " ms                         \xB3\n";

        cout << "\xC0";
        for (int i = 0; i < 65; i++) cout << "\xC4";
        cout << "\xD9\n\n";

        // Operation Times - Total (SINGLE-LINE BOX)
        cout << "\xDA";
        for (int i = 0; i < 65; i++) cout << "\xC4";
        cout << "\xBF\n";

        cout << "\xB3                  TOTAL OPERATION TIME (ms)                      \xB3\n";

        cout << "\xC3";
        for (int i = 0; i < 22; i++) cout << "\xC4";
        cout << "\xC2";
        for (int i = 0; i < 16; i++) cout << "\xC4";
        cout << "\xC2";
        for (int i = 0; i < 16; i++) cout << "\xC4";
        cout << "\xC2";
        for (int i = 0; i < 8; i++) cout << "\xC4";
        cout << "\xB4\n";

        cout << "\xB3  Operation           \xB3      BST       \xB3     Treap      \xB3 Winner \xB3\n";

        cout << "\xC3";
        for (int i = 0; i < 22; i++) cout << "\xC4";
        cout << "\xC5";
        for (int i = 0; i < 16; i++) cout << "\xC4";
        cout << "\xC5";
        for (int i = 0; i < 16; i++) cout << "\xC4";
        cout << "\xC5";
        for (int i = 0; i < 8; i++) cout << "\xC4";
        cout << "\xB4\n";

        // addPost
        cout << "\xB3  addPost()           \xB3 " << setw(12) << total_bst_add << "   \xB3 "
            << setw(12) << total_treap_add << "   \xB3  ";
        if (total_bst_add < total_treap_add) cout << "BST   ";
        else if (total_treap_add < total_bst_add) cout << "Treap ";
        else cout << "Tie   ";
        cout << "\xB3\n";

        // likePost
        cout << "\xB3  likePost()          \xB3 " << setw(12) << total_bst_like << "   \xB3 "
            << setw(12) << total_treap_like << "   \xB3  ";
        if (total_bst_like < total_treap_like) cout << "BST   ";
        else if (total_treap_like < total_bst_like) cout << "Treap ";
        else cout << "Tie   ";
        cout << "\xB3\n";

        // deletePost
        cout << "\xB3  deletePost()        \xB3 " << setw(12) << total_bst_delete << "   \xB3 "
            << setw(12) << total_treap_delete << "   \xB3  ";
        if (total_bst_delete < total_treap_delete) cout << "BST   ";
        else if (total_treap_delete < total_bst_delete) cout << "Treap ";
        else cout << "Tie   ";
        cout << "\xB3\n";

        // getMostPopular
        cout << "\xB3  getMostPopular()    \xB3 " << setw(12) << total_bst_getmostpopular << "   \xB3 "
            << setw(12) << total_treap_getmostpopular << "   \xB3  ";
        if (total_bst_getmostpopular < total_treap_getmostpopular) cout << "BST   ";
        else if (total_treap_getmostpopular < total_bst_getmostpopular) cout << "Treap ";
        else cout << "Tie   ";
        cout << "\xB3\n";

        // getMostRecent
        cout << "\xB3  getMostRecent(k)    \xB3 " << setw(12) << total_bst_getmostrecent << "   \xB3 "
            << setw(12) << total_treap_getmostrecent << "   \xB3  ";
        if (total_bst_getmostrecent < total_treap_getmostrecent) cout << "BST   ";
        else if (total_treap_getmostrecent < total_bst_getmostrecent) cout << "Treap ";
        else cout << "Tie   ";
        cout << "\xB3\n";

        cout << "\xC0";
        for (int i = 0; i < 22; i++) cout << "\xC4";
        cout << "\xC1";
        for (int i = 0; i < 16; i++) cout << "\xC4";
        cout << "\xC1";
        for (int i = 0; i < 16; i++) cout << "\xC4";
        cout << "\xC1";
        for (int i = 0; i < 8; i++) cout << "\xC4";
        cout << "\xD9\n\n";

        // Operation Times - Average (SINGLE-LINE BOX)
        cout << "\xDA";
        for (int i = 0; i < 65; i++) cout << "\xC4";
        cout << "\xBF\n";

        cout << "\xB3                 AVERAGE OPERATION TIME (ms)                     \xB3\n";

        cout << "\xC3";
        for (int i = 0; i < 22; i++) cout << "\xC4";
        cout << "\xC2";
        for (int i = 0; i < 16; i++) cout << "\xC4";
        cout << "\xC2";
        for (int i = 0; i < 16; i++) cout << "\xC4";
        cout << "\xC2";
        for (int i = 0; i < 8; i++) cout << "\xC4";
        cout << "\xB4\n";

        cout << "\xB3  Operation           \xB3      BST       \xB3     Treap      \xB3 Winner \xB3\n";

        cout << "\xC3";
        for (int i = 0; i < 22; i++) cout << "\xC4";
        cout << "\xC5";
        for (int i = 0; i < 16; i++) cout << "\xC4";
        cout << "\xC5";
        for (int i = 0; i < 16; i++) cout << "\xC4";
        cout << "\xC5";
        for (int i = 0; i < 8; i++) cout << "\xC4";
        cout << "\xB4\n";

        // addPost avg
        cout << "\xB3  addPost()           \xB3 " << setw(12) << avg_bst_add << "   \xB3 "
            << setw(12) << avg_treap_add << "   \xB3  ";
        if (avg_bst_add < avg_treap_add) cout << "BST   ";
        else if (avg_treap_add < avg_bst_add) cout << "Treap ";
        else cout << "Tie   ";
        cout << "\xB3\n";

        // likePost avg
        cout << "\xB3  likePost()          \xB3 " << setw(12) << avg_bst_like << "   \xB3 "
            << setw(12) << avg_treap_like << "   \xB3  ";
        if (avg_bst_like < avg_treap_like) cout << "BST   ";
        else if (avg_treap_like < avg_bst_like) cout << "Treap ";
        else cout << "Tie   ";
        cout << "\xB3\n";

        // deletePost avg
        cout << "\xB3  deletePost()        \xB3 " << setw(12) << avg_bst_delete << "   \xB3 "
            << setw(12) << avg_treap_delete << "   \xB3  ";
        if (avg_bst_delete < avg_treap_delete) cout << "BST   ";
        else if (avg_treap_delete < avg_bst_delete) cout << "Treap ";
        else cout << "Tie   ";
        cout << "\xB3\n";

        cout << "\xC0";
        for (int i = 0; i < 22; i++) cout << "\xC4";
        cout << "\xC1";
        for (int i = 0; i < 16; i++) cout << "\xC4";
        cout << "\xC1";
        for (int i = 0; i < 16; i++) cout << "\xC4";
        cout << "\xC1";
        for (int i = 0; i < 8; i++) cout << "\xC4";
        cout << "\xD9\n\n";

        // Tree Structure Analysis (SINGLE-LINE BOX)
        if (bst_height >= 0 && treap_height >= 0)
        {
            cout << "\xDA";
            for (int i = 0; i < 65; i++) cout << "\xC4";
            cout << "\xBF\n";

            cout << "\xB3                    TREE STRUCTURE ANALYSIS                      \xB3\n";

            cout << "\xC3";
            for (int i = 0; i < 22; i++) cout << "\xC4";
            cout << "\xC2";
            for (int i = 0; i < 16; i++) cout << "\xC4";
            cout << "\xC2";
            for (int i = 0; i < 16; i++) cout << "\xC4";
            cout << "\xC2";
            for (int i = 0; i < 8; i++) cout << "\xC4";
            cout << "\xB4\n";

            cout << "\xB3  Metric              \xB3      BST       \xB3     Treap      \xB3 Winner \xB3\n";

            cout << "\xC3";
            for (int i = 0; i < 22; i++) cout << "\xC4";
            cout << "\xC5";
            for (int i = 0; i < 16; i++) cout << "\xC4";
            cout << "\xC5";
            for (int i = 0; i < 16; i++) cout << "\xC4";
            cout << "\xC5";
            for (int i = 0; i < 8; i++) cout << "\xC4";
            cout << "\xB4\n";

            cout << "\xB3  Tree Height         \xB3 " << setw(14) << bst_height << " \xB3 "
                << setw(14) << treap_height << " \xB3  ";
            if (bst_height < treap_height) cout << " BST ";
            else if (treap_height < bst_height) cout << "Treap";
            else cout << " Tie ";
            cout << " \xB3\n";

            int optimal_height = (num_posts > 0) ? (int)ceil(log2(num_posts + 1)) - 1 : 0;

            cout << "\xB3  Optimal Height      \xB3 " << setw(14) << optimal_height
                << " \xB3 " << setw(14) << optimal_height << " \xB3   N/A  \xB3\n";

            double bst_balance = (optimal_height > 0) ? (double)bst_height / optimal_height : 0.0;
            double treap_balance = (optimal_height > 0) ? (double)treap_height / optimal_height : 0.0;

            cout << fixed << setprecision(2);
            cout << "\xB3  Balance Factor      \xB3 " << setw(14) << bst_balance << " \xB3 "
                << setw(14) << treap_balance << " \xB3  ";
            if (bst_balance < treap_balance) cout << " BST ";
            else if (treap_balance < bst_balance) cout << "Treap";
            else cout << " Tie ";
            cout << " \xB3\n";

            cout << fixed << setprecision(4);

            cout << "\xC0";
            for (int i = 0; i < 22; i++) cout << "\xC4";
            cout << "\xC1";
            for (int i = 0; i < 16; i++) cout << "\xC4";
            cout << "\xC1";
            for (int i = 0; i < 16; i++) cout << "\xC4";
            cout << "\xC1";
            for (int i = 0; i < 8; i++) cout << "\xC4";
            cout << "\xD9\n\n";
        }

        // Performance Summary (SINGLE-LINE BOX)
        cout << "\xDA";
        for (int i = 0; i < 65; i++) cout << "\xC4";
        cout << "\xBF\n";

        cout << "\xB3                      PERFORMANCE SUMMARY                        \xB3\n";

        cout << "\xC3";
        for (int i = 0; i < 65; i++) cout << "\xC4";
        cout << "\xB4\n";

        int bst_wins = 0, treap_wins = 0;

        if (total_bst_add < total_treap_add) bst_wins++; else if (total_treap_add < total_bst_add) treap_wins++;
        if (total_bst_like < total_treap_like) bst_wins++; else if (total_treap_like < total_bst_like) treap_wins++;
        if (total_bst_delete < total_treap_delete) bst_wins++; else if (total_treap_delete < total_bst_delete) treap_wins++;
        if (total_bst_getmostpopular < total_treap_getmostpopular) bst_wins++;
        else if (total_treap_getmostpopular < total_bst_getmostpopular) treap_wins++;
        if (total_bst_getmostrecent < total_treap_getmostrecent) bst_wins++;
        else if (total_treap_getmostrecent < total_bst_getmostrecent) treap_wins++;

        cout << "\xB3                                                                 \xB3\n";
        cout << "\xB3  BST Wins:      " << setw(2) << bst_wins << " / 5 operations                               \xB3\n";
        cout << "\xB3  Treap Wins:    " << setw(2) << treap_wins << " / 5 operations                               \xB3\n";
        cout << "\xB3                                                                 \xB3\n";

        cout << "\xB3  Overall Winner: ";
        if (bst_wins > treap_wins)
            cout << "BST (Better for " << bst_wins << " operations)";
        else if (treap_wins > bst_wins)
            cout << "Treap (Better for " << treap_wins << " operations)";
        else
            cout << "TIE (Equal performance)";

        int padding = 43;
        if (bst_wins > treap_wins) padding -= 24 + to_string(bst_wins).length();
        else if (treap_wins > bst_wins) padding -= 26 + to_string(treap_wins).length();
        else padding -= 19;

        for (int i = 0; i < padding; i++) cout << " ";
        cout << "\xB3\n";

        cout << "\xB3                                                                 \xB3\n";

        cout << "\xC0";
        for (int i = 0; i < 65; i++) cout << "\xC4";
        cout << "\xD9\n\n";

        // Key Insights (SINGLE-LINE BOX)
        cout << "\xDA";
        for (int i = 0; i < 65; i++) cout << "\xC4";
        cout << "\xBF\n";

        cout << "\xB3                          KEY INSIGHTS                           \xB3\n";

        cout << "\xC3";
        for (int i = 0; i < 65; i++) cout << "\xC4";
        cout << "\xB4\n";

        cout << "\xB3                                                                 \xB3\n";

        if (total_treap_getmostpopular < total_bst_getmostpopular * 0.1)
        {
            double speedup = total_bst_getmostpopular / total_treap_getmostpopular;
            cout << "\xB3  \x10 Treap getMostPopular() is " << setprecision(1) << speedup
                << "x faster (O(1) vs O(n))         \xB3\n";
        }

        if (bst_height >= 0 && treap_height >= 0 && treap_height < bst_height * 0.8)
        {
            cout << "\xB3  \x10 Treap maintains better balance (";
            cout << setprecision(0) << ((1.0 - (double)treap_height / bst_height) * 100);
            cout << "% shorter)                  \xB3\n";
        }

        if (total_treap_make > total_bst_make * 1.2)
        {
            double overhead = ((total_treap_make / total_bst_make) - 1.0) * 100;
            cout << "\xB3  \x10 Treap has " << setprecision(1) << overhead
                << "% construction overhead (rotations)   \xB3\n";
        }

        cout << "\xB3                                                                 \xB3\n";

        cout << "\xC0";
        for (int i = 0; i < 65; i++) cout << "\xC4";
        cout << "\xD9\n\n";

        cout << defaultfloat << setprecision(6);
    }
};


//////////////////////////////////////////////
//                                          //
//           EXPORT METRICS TO CSV          //
//                                          //
//////////////////////////////////////////////

void exportMetricsToCSV(
    int num_posts,
    double total_bst_make, double total_bst_add, double total_bst_like,
    double total_bst_delete, double total_bst_getmostpopular, double total_bst_getmostrecent,
    double total_treap_make, double total_treap_add, double total_treap_like,
    double total_treap_delete, double total_treap_getmostpopular, double total_treap_getmostrecent,
    int bst_height, int treap_height,
    int treap_rotations = 0,
    double bst_search_time = 0.0,
    double treap_search_time = 0.0,
    string filename = "performance_metrics.csv")
{
    ofstream file(filename);
    file << fixed << setprecision(6);

    // Calculate averages
    double avg_bst_add = (num_posts > 0) ? total_bst_add / num_posts : 0.0;
    double avg_treap_add = (num_posts > 0) ? total_treap_add / num_posts : 0.0;
    double avg_bst_like = (num_posts > 0) ? total_bst_like / num_posts : 0.0;
    double avg_treap_like = (num_posts > 0) ? total_treap_like / num_posts : 0.0;
    double avg_bst_delete = (num_posts > 0) ? total_bst_delete / num_posts : 0.0;
    double avg_treap_delete = (num_posts > 0) ? total_treap_delete / num_posts : 0.0;
    double avg_bst_search = (num_posts > 0) ? bst_search_time / num_posts : 0.0;
    double avg_treap_search = (num_posts > 0) ? treap_search_time / num_posts : 0.0;

    // Calculate balance factors
    int optimal_height = (num_posts > 0) ? (int)ceil(log2(num_posts + 1)) - 1 : 0;
    double bst_balance_factor = (optimal_height > 0) ? (double)bst_height / optimal_height : 0.0;
    double treap_balance_factor = (optimal_height > 0) ? (double)treap_height / optimal_height : 0.0;

    // Write header
    file << "Metric,BST,Treap\n";

    // === CONSTRUCTION & STRUCTURE ===
    file << "Tree Construction (ms)," << total_bst_make << "," << total_treap_make << "\n";
    file << "Tree Height," << bst_height << "," << treap_height << "\n";
    file << "Optimal Height," << optimal_height << "," << optimal_height << "\n";
    file << "Balance Factor," << bst_balance_factor << "," << treap_balance_factor << "\n";
    file << "Number of Rotations,0," << treap_rotations << "\n";

    // === TOTAL OPERATION TIMES ===
    file << "Total addPost (ms)," << total_bst_add << "," << total_treap_add << "\n";
    file << "Total likePost (ms)," << total_bst_like << "," << total_treap_like << "\n";
    file << "Total deletePost (ms)," << total_bst_delete << "," << total_treap_delete << "\n";
    file << "Total Search (ms)," << bst_search_time << "," << treap_search_time << "\n";
    file << "getMostPopular (ms)," << total_bst_getmostpopular << "," << total_treap_getmostpopular << "\n";
    file << "getMostRecent (ms)," << total_bst_getmostrecent << "," << total_treap_getmostrecent << "\n";

    // === AVERAGE OPERATION TIMES ===
    file << "Avg addPost (ms)," << avg_bst_add << "," << avg_treap_add << "\n";
    file << "Avg likePost (ms)," << avg_bst_like << "," << avg_treap_like << "\n";
    file << "Avg deletePost (ms)," << avg_bst_delete << "," << avg_treap_delete << "\n";
    file << "Avg Search (ms)," << avg_bst_search << "," << avg_treap_search << "\n";

    file.close();

    cout << "\xFE Metrics exported to " << filename << endl;
}

void exportProgressionData(
    vector<double>& bst_times,
    vector<double>& treap_times,
    vector<int>& tree_sizes,
    string filename = "insertion_progression.csv")
{
    ofstream file(filename);

    file << "TreeSize,BST_Time,Treap_Time\n";

    for (size_t i = 0; i < tree_sizes.size(); i++)
    {
        file << tree_sizes[i] << ","
            << bst_times[i] << ","
            << treap_times[i] << "\n";
    }

    file.close();

    cout << "\xFE Progression data exported to " << filename << endl;
}



// Helper to print spaces
void printspaces(int n)
{
    for (int i = 0; i < n; ++i)
        cout << " ";
}

// ---------------------------------------------------------
//           VISUALIZER FOR BST
// ---------------------------------------------------------

int getVisualHeight(BSTNode* root) 
{
    if (!root) return 0;
    int l = getVisualHeight(root->left);
    int r = getVisualHeight(root->right);
    return (l > r ? l : r) + 1;
}

void printBST(BSTNode* root)
{
    if (!root) return;

    // Create dummy nodes for visualization (Star = *, Space = " ")
    BSTNode* star_node = new BSTNode(Post("*", 0, 0));
    BSTNode* space_node = new BSTNode(Post(" ", 0, 0));

    queue<BSTNode*> Q;
    Q.push(root);

    BSTNode* temp = NULL;
    int i = 0;

    int h = getVisualHeight(root);
    int max_nodes = pow(2, h) - 1; // Total nodes in a perfect tree of this height

    int current_level = 0;
    int nodes_in_level = 1;
    int nodes_printed = 0;

    while (current_level < h)
    {
        // Spacing before first node of the level
        int space_between = pow(2, h - current_level + 1) - 1;
        int space_initial = pow(2, h - current_level) - 1;

        printspaces(space_initial);

        for (int j = 0; j < nodes_in_level; j++)
        {
            temp = Q.front();
            Q.pop();

            if (temp) 
            {
                string display = temp->data.postid;
                // Truncate long IDs for cleaner tree visualization
                if (display.length() > 6)
                    display = display.substr(0, 6);

                cout << display;

                if (temp->data.postid == "*" || temp->data.postid == " ") {
                    Q.push(space_node); // Children of empty nodes are empty
                    Q.push(space_node);
                }
                else {
                    Q.push(temp->left ? temp->left : star_node);
                    Q.push(temp->right ? temp->right : star_node);
                }
            }
            else {
                cout << " ";
                Q.push(NULL); 
                Q.push(NULL);
            }

            printspaces(space_between);
        }

        cout << endl << endl;
        nodes_in_level *= 2;
        current_level++;
    }

    delete star_node;
    delete space_node;
}

// ---------------------------------------------------------
//           VISUALIZER FOR TREAP
// ---------------------------------------------------------

int getVisualHeight(TreapNode* root) {
    if (!root) return 0;
    int l = getVisualHeight(root->left);
    int r = getVisualHeight(root->right);
    return (l > r ? l : r) + 1;
}

void printTreap(TreapNode* root)
{
    if (!root) return;

    TreapNode* star_node = new TreapNode(Post("*", 0, 0));
    TreapNode* space_node = new TreapNode(Post(" ", 0, 0));

    queue<TreapNode*> Q;
    Q.push(root);

    TreapNode* temp = NULL;

    int h = getVisualHeight(root);
    int current_level = 0;
    int nodes_in_level = 1;

    while (current_level < h)
    {
        int space_between = pow(2, h - current_level + 1) - 2;
        int space_initial = pow(2, h - current_level) - 1;

        printspaces(space_initial);

        for (int j = 0; j < nodes_in_level; j++)
        {
            temp = Q.front();
            Q.pop();

            if (temp) 
            {
                string display = temp->data.postid;
                // Truncate long IDs for cleaner tree visualization
                if (display.length() > 6) 
                    display = display.substr(0, 6);

                cout << display;

                if (temp->data.postid == "*" || temp->data.postid == " ") 
                {
                    Q.push(space_node);
                    Q.push(space_node);
                }
                else 
                {
                    Q.push(temp->left ? temp->left : star_node);
                    Q.push(temp->right ? temp->right : star_node);
                }
            }
            printspaces(space_between);
        }
        cout << endl << endl;
        nodes_in_level *= 2;
        current_level++;
    }
    delete star_node;
    delete space_node;
}