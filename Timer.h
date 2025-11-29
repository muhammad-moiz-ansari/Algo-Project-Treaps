#pragma once
#include <iostream>
#include <chrono>
#include <string>
using namespace std;
using namespace std::chrono;

class Timer
{
private:
    time_point<high_resolution_clock> start_time;
    string operation_name;

public:
    Timer(const string& op_name)
    {
        operation_name = op_name;
        start_time = high_resolution_clock::now();
    }

    double stop()
    {
        auto end_time = high_resolution_clock::now();
        //auto duration = duration_cast<milliseconds>(end_time - start_time);
		double duration_ms = duration_cast<microseconds>(end_time - start_time).count() / 1000.0;   // Convert to milliseconds with decimal
        return duration_ms;
    }

    ~Timer()
    {
        auto end_time = high_resolution_clock::now();
        //auto duration = duration_cast<milliseconds>(end_time - start_time);
        double duration_ms = duration_cast<microseconds>(end_time - start_time).count() / 1000.0;   // Convert to milliseconds with decimal
        cout << operation_name << " took: " << duration_ms << " ms [" << duration_ms / 1000.0 << " sec]" << endl;
    }
};