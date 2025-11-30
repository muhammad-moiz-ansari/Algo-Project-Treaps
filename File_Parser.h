#pragma once
#include <zstd.h>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <nlohmann/json.hpp>
#include <chrono>
#include "Timer.h"
using json = nlohmann::json;
using namespace std;

template<typename T>
void parseZST(T& tree, const string& filename, long int& scan_limit, double& total_add_time, double max_time = 60.0, const bool& do_limit_time = true)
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
    long int count = 0;

    // Start Timer
    auto start_time = std::chrono::high_resolution_clock::now();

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

            // Split by newlines
            stringstream ss(decompressed);
            string line;

            while (getline(ss, line))
            {
                // 1. Check Scan Limit
                if (count >= scan_limit)
                    break;

                if (line.empty()) continue;

                // 2. Check Time Limit (Every 1000 rows)
                if (do_limit_time && count % 1000 == 0)
                {
                    auto current_time = std::chrono::high_resolution_clock::now();
                    double elapsed = std::chrono::duration<double>(current_time - start_time).count();

                    if (elapsed > max_time)
                    {
                        cout << "\n[TIMEOUT] Max scan time of " << max_time << "s exceeded at row " << count << ".\n";
                        scan_limit = count; // Update limit to stop outer loops
                        break;
                    }
                }

                try {
                    // Parse JSON line
                    json j = json::parse(line);

                    string id = j["id"].get<string>();
                    long long ts = j["created_utc"].get<long long>();
                    int score = j["score"].get<int>();

                    auto t_start = std::chrono::high_resolution_clock::now();
                    tree.addPost(id, ts, score);
                    auto t_end = std::chrono::high_resolution_clock::now();

                    total_add_time += std::chrono::duration_cast<std::chrono::microseconds>(t_end - t_start).count() / 1000.0;

                    count++;
                    if (count % 100000 == 0)
                        cout << count << "\r"; // \r for clean overwriting
                }
                catch (json::exception& e) {
                    continue; // Skip malformed lines silently
                }
            }

            // Handle incomplete last line
            if (!ss.eof())
                leftover = line;
            else
                leftover = "";

            // Break middle loop if limit reached
            if (count >= scan_limit) 
                break;
        }
        // Break outer loop if limit reached
        if (count >= scan_limit) 
            break;
    }

    ZSTD_freeDStream(dstream);
    cout << "Rows scanned: " << count << endl;
}

template<typename T>
void parseCSV(T& tree, const string& filename, long int& scan_limit, double& total_add_time, double max_time = 60.0, const bool& do_limit_time = true)
{
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        return;
    }
    cout << "Scanning file \"" << filename << "\"...\n";

    string line, word;
    getline(file, line); // Discard header
    long int count = 0;

    auto start_time = std::chrono::high_resolution_clock::now();

    while (getline(file, line))
    {
        if (count >= scan_limit) break;

        // Time Limit Check (Every 1000 rows)
        if (do_limit_time && count % 1000 == 0) {
            auto curr = std::chrono::high_resolution_clock::now();
            double elapsed = std::chrono::duration<double>(curr - start_time).count();
            if (elapsed > max_time) {
                cout << "\n[TIMEOUT] Stopped at row " << count << ".\n";
                scan_limit = count;
                break;
            }
        }

        stringstream ss(line);
        vector<string> row;
        while (getline(ss, word, ',')) row.push_back(word);

        if (row.size() >= 3)
        {
            string id = row[0];
            long long ts = stoll(row[1]);
            int score = stoi(row[2]);

            auto t_start = std::chrono::high_resolution_clock::now();
            tree.addPost(id, ts, score);
            auto t_end = std::chrono::high_resolution_clock::now();

            total_add_time += std::chrono::duration_cast<std::chrono::microseconds>(t_end - t_start).count() / 1000.0;
        }

        count++;
        if (count % 100000 == 0) 
            cout << count << "\r"; // \r overwrites line (cleaner)
    }

    file.close();
    cout << "Rows scanned: " << count << endl;
}