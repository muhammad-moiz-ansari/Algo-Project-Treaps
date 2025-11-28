#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Post
{
    string postid;
    long long timestamp;
    int score;

    Post(string id = "", long long ts = 0, float s = 0)
    {
        postid = id;
        timestamp = ts;
        score = s;
    }
};