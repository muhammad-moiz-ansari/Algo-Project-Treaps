#pragma once
#include <zstd.h>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <nlohmann/json.hpp>
#include "BST.h"
using json = nlohmann::json;
using namespace std;

template<typename T>
void parseRedditZST(vector<Post>& posts, T& tree, const string& filename, const int& scan_limit)
{
    // Setup ZSTD decompressor
    ZSTD_DStream* dstream = ZSTD_createDStream();
    if (dstream == NULL) 
    {
        cerr << "Error: Failed to create ZSTD decompressor" << endl;
        return;
    }
    ZSTD_initDStream(dstream);

    // Open compressed file
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        return;
    }
    else
        cout << "Scanning file \"" << filename << "\"...\n";

    // Create input/output buffers for streaming
    vector<char> input_buffer(ZSTD_DStreamInSize());
    vector<char> output_buffer(ZSTD_DStreamOutSize());

    string leftover = "";  // For incomplete lines
    int count = 0;

    while (count < scan_limit && !file.eof())
    {
        // Read compressed chunk
        file.read(input_buffer.data(), input_buffer.size());
        size_t bytes_read = file.gcount();

        // Decompress chunk
        ZSTD_inBuffer input = { input_buffer.data(), bytes_read, 0 };

        while (input.pos < input.size) {
            ZSTD_outBuffer output = { output_buffer.data(), output_buffer.size(), 0 };

            // Decompress
            size_t result = ZSTD_decompressStream(dstream, &output, &input);

            // Process decompressed data
            string decompressed(output_buffer.data(), output.pos);
            decompressed = leftover + decompressed;

            // Split by newlines (like your CSV approach)
            stringstream ss(decompressed);
            string line;

            while (getline(ss, line))
            {
                if (count >= scan_limit)
                    break;
                if (line.empty())
                    continue;

                try {
                    // Parse JSON line
                    json j = json::parse(line);
                    //posts.emplace_back(j["id"].get<string>(), j["created_utc"].get<long long>(), j["score"].get<int>());
					tree.addPost(j["id"].get<string>(), j["created_utc"].get<long long>(), j["score"].get<int>());

                    count++;
                    if (count % 100000 == 0)
                        cout << count << endl;
                }
                catch (json::exception& e) {
                    if (count % 50000 == 0)
                        cout << "Skip malformed JSON lines";
                    continue;
                }
            }

            // Handle incomplete last line
            if (!ss.eof())
                leftover = line;
            
            else
                leftover = "";
        }
    }
    ZSTD_freeDStream(dstream);
    
    cout << "Rows scanned: " << count << endl;
}

template<typename T>
void parseCSV(vector<Post>& posts, T& tree, const string& filename, const int& scan_limit)
{
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        return;
    }
    else
        cout << "Scanning file \"" << filename << "\"...\n";

    string line, word;
    getline(file, line);		//Discard header
    int count = 0;

    int i = 0;
    while (getline(file, line))
    {
        if (count >= scan_limit)
            break;

        stringstream ss(line);		//To read each word by splitting string with ','
        vector <string> row;

        while (getline(ss, word, ','))
            row.push_back(word);

        if (row.size() >= 3)
        {
            //posts.emplace_back(row[0], stoll(row[1]), stoi(row[2]));
			tree.addPost(row[0], stoll(row[1]), stoi(row[2]));
        }

        count++;
        if (count % 100000 == 0)
            cout << count << endl;
    }
}