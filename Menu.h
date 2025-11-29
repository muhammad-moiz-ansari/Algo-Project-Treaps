#pragma once
#include <iostream>
#include <chrono>
#include <windows.h>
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
		cout << "=================================================================\n"
				"|     REDDIT FEED ANALYTICS: BST vs TREAP PERFORMANCE STUDY     |\n"
				"|===============================================================|\n"
				"|                                                               |\n"
				"|     Dataset: Pushshift Reddit 2019                            |\n"
				"|                                                               |\n"
				"=================================================================\n\n\n";
	}

	static int selectDatasetSize()
	{
		cout << "\nSelect No. of Posts to Scan:\n"
			 << "1. Extra Large (5M posts)\n"
			 << "2. Large       (1M posts)\n"
			 << "3. Medium      (200K posts)\n"
			 << "4. Small       (50K posts)\n"
			 << "5. Testing     (100 posts)\n"
			 << "0. Exit\n"
			 << "Enter option (0-5): ";
		while(true)
		{
			int option;
			cin >> option;
			if (option >= 0 && option <= 5)
				return option;
			else
				cout << "Invalid option! Please enter a number between 0 and 5: ";
		}
	}

	static int selectDataset()
	{
		cout << "\nSelect the Dataset to Scan:\n"
			<< "1. TGZ Format\n"
			<< "2. CSV Format\n"
			//<< "3. Make New Tree\n"
			<< "0. Exit\n"
			<< "Enter option (0-2): ";
		while (true)
		{
			int option;
			cin >> option;
			if (option >= 0 && option <= 2)
				return option;
			else
				cout << "Invalid option! Please enter a number between 0 and 2: ";
		}
	}

	static void selectTrees(bool& isBST, bool& isTreap)
	{
		if (!isBST || !isTreap)
		{
			cout << "\nSelect the Tree to make:\n";
			if (!isBST)
				cout << "1. BST Tree\n";
			else
				cout << "1. BST Tree (Already implemented)\n";
			if(!isTreap)
			cout << "2. Treap Tree\n";
			else
				cout << "2. Treap Tree (Already implemented)\n";
			if(!isBST && !isTreap)
			cout << "3. Both BST & Treap Tree\n";
			cout << "0. Exit\n";
			cout << "Enter option (0-3): ";
			
			while (true)
			{
				int option;
				cin >> option;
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
		cout << "\nMAIN MENU - Select an Operation:\n"
			<< "1. Make Treap\n"
			<< "2. Make BST\n"
			<< "3. Run Treap System\n"
			<< "4. Run BST System\n"
			<< "5. Run both BST & Treap\n"
			<< "6. Get Comparison Analysis\n"
			<< "7. Generate Graph\n"
			<< "0. Exit\n"
			<< "Enter option (0-7): ";
		while (true)
		{
			int option;
			cin >> option;
			if (option >= 0 && option <= 7)
				return option;
			else
				cout << "Invalid option! Please enter a number between 0 and 7: ";
		}
	}

	static int displayPostMenu()
	{
		cout << "\n----- Welcom to Ansarigram ------\n"
			<< "Select an Operation : \n"
			<< "1. Add Post\n"
			<< "2. Like Post\n"
			<< "3. Delete Post\n"
			<< "4. Get Most Popular Post\n"
			<< "5. Get K Most Recent Posts\n"
			<< "0. Exit\n"
			<< "Enter option (0-5): ";
		while (true)
		{
			int option;
			cin >> option;
			if (option >= 0 && option <= 5)
				return option;
			else
				cout << "Invalid option! Please enter a number between 0 and 5: ";
		}
	}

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

        // Header
        cout << "\n\n";
        cout << "=================================================================\n";
        cout << "|     REDDIT FEED ANALYTICS: BST vs TREAP PERFORMANCE STUDY     |\n";
        cout << "|===============================================================|\n";
        cout << "|                                                               |\n";
        cout << "|     Dataset: Pushshift Reddit 2019                           |\n";
        cout << "|     Posts Processed: " << setw(8) << num_posts << "                                  |\n";
        cout << "|                                                               |\n";
        cout << "=================================================================\n\n";

        // Construction Time
        cout << "┌─────────────────────────────────────────────────────────────────┐\n";
        cout << "│                    CONSTRUCTION TIME (ms)                       │\n";
        cout << "├─────────────────────────────────────────────────────────────────┤\n";
        cout << "│  BST Tree Build:     " << setw(12) << total_bst_make << " ms                      │\n";
        cout << "│  Treap Tree Build:   " << setw(12) << total_treap_make << " ms                      │\n";
        cout << "└─────────────────────────────────────────────────────────────────┘\n\n";

        // Operation Times - Total
        cout << "┌─────────────────────────────────────────────────────────────────┐\n";
        cout << "│                  TOTAL OPERATION TIME (ms)                      │\n";
        cout << "├──────────────────────┬────────────────┬────────────────┬────────┤\n";
        cout << "│  Operation           │      BST       │     Treap      │ Winner │\n";
        cout << "├──────────────────────┼────────────────┼────────────────┼────────┤\n";

        cout << "│  addPost()           │ " << setw(12) << total_bst_add << "   │ "
            << setw(12) << total_treap_add << "   │   ";
        if (total_bst_add < total_treap_add) cout << "BST";
        else if (total_treap_add < total_bst_add) cout << "Treap";
        else cout << "Tie";
        cout << "   │\n";

        cout << "│  likePost()          │ " << setw(12) << total_bst_like << "   │ "
            << setw(12) << total_treap_like << "   │   ";
        if (total_bst_like < total_treap_like) cout << "BST";
        else if (total_treap_like < total_bst_like) cout << "Treap";
        else cout << "Tie";
        cout << "   │\n";

        cout << "│  deletePost()        │ " << setw(12) << total_bst_delete << "   │ "
            << setw(12) << total_treap_delete << "   │   ";
        if (total_bst_delete < total_treap_delete) cout << "BST";
        else if (total_treap_delete < total_bst_delete) cout << "Treap";
        else cout << "Tie";
        cout << "   │\n";

        cout << "│  getMostPopular()    │ " << setw(12) << total_bst_getmostpopular << "   │ "
            << setw(12) << total_treap_getmostpopular << "   │   ";
        if (total_bst_getmostpopular < total_treap_getmostpopular) cout << "BST";
        else if (total_treap_getmostpopular < total_bst_getmostpopular) cout << "Treap";
        else cout << "Tie";
        cout << " │\n";

        cout << "│  getMostRecent(k)    │ " << setw(12) << total_bst_getmostrecent << "   │ "
            << setw(12) << total_treap_getmostrecent << "   │   ";
        if (total_bst_getmostrecent < total_treap_getmostrecent) cout << "BST";
        else if (total_treap_getmostrecent < total_bst_getmostrecent) cout << "Treap";
        else cout << "Tie";
        cout << " │\n";

        cout << "└──────────────────────┴────────────────┴────────────────┴────────┘\n\n";

        // Operation Times - Average
        cout << "┌─────────────────────────────────────────────────────────────────┐\n";
        cout << "│                 AVERAGE OPERATION TIME (ms)                     │\n";
        cout << "├──────────────────────┬────────────────┬────────────────┬────────┤\n";
        cout << "│  Operation           │      BST       │     Treap      │ Winner │\n";
        cout << "├──────────────────────┼────────────────┼────────────────┼────────┤\n";

        cout << "│  addPost()           │ " << setw(12) << avg_bst_add << "   │ "
            << setw(12) << avg_treap_add << "   │   ";
        if (avg_bst_add < avg_treap_add) cout << "BST";
        else if (avg_treap_add < avg_bst_add) cout << "Treap";
        else cout << "Tie";
        cout << "   │\n";

        cout << "│  likePost()          │ " << setw(12) << avg_bst_like << "   │ "
            << setw(12) << avg_treap_like << "   │   ";
        if (avg_bst_like < avg_treap_like) cout << "BST";
        else if (avg_treap_like < avg_bst_like) cout << "Treap";
        else cout << "Tie";
        cout << "   │\n";

        cout << "│  deletePost()        │ " << setw(12) << avg_bst_delete << "   │ "
            << setw(12) << avg_treap_delete << "   │   ";
        if (avg_bst_delete < avg_treap_delete) cout << "BST";
        else if (avg_treap_delete < avg_bst_delete) cout << "Treap";
        else cout << "Tie";
        cout << "   │\n";

        cout << "└──────────────────────┴────────────────┴────────────────┴────────┘\n\n";

        // Tree Structure Analysis
        if (bst_height >= 0 && treap_height >= 0)
        {
            cout << "┌─────────────────────────────────────────────────────────────────┐\n";
            cout << "│                    TREE STRUCTURE ANALYSIS                      │\n";
            cout << "├──────────────────────┬────────────────┬────────────────┬────────┤\n";
            cout << "│  Metric              │      BST       │     Treap      │ Winner │\n";
            cout << "├──────────────────────┼────────────────┼────────────────┼────────┤\n";

            cout << "│  Tree Height         │ " << setw(14) << bst_height << " │ "
                << setw(14) << treap_height << " │   ";
            if (bst_height < treap_height) cout << "BST";
            else if (treap_height < bst_height) cout << "Treap";
            else cout << "Tie";
            cout << "   │\n";

            // Calculate theoretical optimal height
            int optimal_height = (num_posts > 0) ? (int)ceil(log2(num_posts + 1)) - 1 : 0;

            cout << "│  Optimal Height      │ " << setw(14) << optimal_height
                << " │ " << setw(14) << optimal_height << " │   N/A  │\n";

            // Balance factor (how far from optimal)
            double bst_balance = (optimal_height > 0) ? (double)bst_height / optimal_height : 0.0;
            double treap_balance = (optimal_height > 0) ? (double)treap_height / optimal_height : 0.0;

            cout << fixed << setprecision(2);
            cout << "│  Balance Factor      │ " << setw(14) << bst_balance << " │ "
                << setw(14) << treap_balance << " │   ";
            if (bst_balance < treap_balance) cout << "BST";
            else if (treap_balance < bst_balance) cout << "Treap";
            else cout << "Tie";
            cout << "   │\n";

            cout << fixed << setprecision(4);
            cout << "└──────────────────────┴────────────────┴────────────────┴────────┘\n\n";
        }

        // Performance Summary
        cout << "┌─────────────────────────────────────────────────────────────────┐\n";
        cout << "│                      PERFORMANCE SUMMARY                        │\n";
        cout << "├─────────────────────────────────────────────────────────────────┤\n";

        // Count wins
        int bst_wins = 0, treap_wins = 0;

        if (total_bst_add < total_treap_add) bst_wins++; else if (total_treap_add < total_bst_add) treap_wins++;
        if (total_bst_like < total_treap_like) bst_wins++; else if (total_treap_like < total_bst_like) treap_wins++;
        if (total_bst_delete < total_treap_delete) bst_wins++; else if (total_treap_delete < total_bst_delete) treap_wins++;
        if (total_bst_getmostpopular < total_treap_getmostpopular) bst_wins++;
        else if (total_treap_getmostpopular < total_bst_getmostpopular) treap_wins++;
        if (total_bst_getmostrecent < total_treap_getmostrecent) bst_wins++;
        else if (total_treap_getmostrecent < total_bst_getmostrecent) treap_wins++;

        cout << "│                                                               │\n";
        cout << "│  BST Wins:      " << setw(2) << bst_wins << " / 5 operations                              │\n";
        cout << "│  Treap Wins:    " << setw(2) << treap_wins << " / 5 operations                              │\n";
        cout << "│                                                               │\n";

        // Overall winner
        cout << "│  Overall Winner: ";
        if (bst_wins > treap_wins)
            cout << "BST (Better for " << bst_wins << " operations)";
        else if (treap_wins > bst_wins)
            cout << "Treap (Better for " << treap_wins << " operations)";
        else
            cout << "TIE (Equal performance)";

        // Pad to align
        int padding = 43;
        if (bst_wins > treap_wins) padding -= 27 + to_string(bst_wins).length();
        else if (treap_wins > bst_wins) padding -= 29 + to_string(treap_wins).length();
        else padding -= 25;

        for (int i = 0; i < padding; i++) cout << " ";
        cout << "│\n";

        cout << "│                                                               │\n";
        cout << "└─────────────────────────────────────────────────────────────────┘\n\n";

        // Key Insights
        cout << "┌─────────────────────────────────────────────────────────────────┐\n";
        cout << "│                         KEY INSIGHTS                            │\n";
        cout << "├─────────────────────────────────────────────────────────────────┤\n";
        cout << "│                                                               │\n";

        // Insight 1: getMostPopular
        if (total_treap_getmostpopular < total_bst_getmostpopular * 0.1)
        {
            double speedup = total_bst_getmostpopular / total_treap_getmostpopular;
            cout << "│  ★ Treap getMostPopular() is " << setprecision(1) << speedup
                << "x faster (O(1) vs O(n)) │\n";
        }

        // Insight 2: Tree balance
        if (bst_height >= 0 && treap_height >= 0 && treap_height < bst_height * 0.8)
        {
            cout << "│  ★ Treap maintains better balance (";
            cout << setprecision(0) << ((1.0 - (double)treap_height / bst_height) * 100);
            cout << "% shorter)       │\n";
        }

        // Insight 3: Construction overhead
        if (total_treap_make > total_bst_make * 1.2)
        {
            double overhead = ((total_treap_make / total_bst_make) - 1.0) * 100;
            cout << "│  ★ Treap has " << setprecision(1) << overhead
                << "% construction overhead (rotations)   │\n";
        }

        cout << "│                                                               │\n";
        cout << "└─────────────────────────────────────────────────────────────────┘\n\n";

        // Reset precision
        cout << defaultfloat << setprecision(6);
    }
};