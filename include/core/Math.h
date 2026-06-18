#pragma once


struct MyVector2f
{
    float x;
    float y;

    MyVector2f() : x(0.0f), y(0.0f) {}
    MyVector2f(float _x, float _y) : x(_x), y(_y) {}
};

struct MyVector2i
{
    int x;
    int y;

    MyVector2i() : x(0), y(0) {}
    MyVector2i(int _x, int _y) : x(_x), y(_y) {}
};


