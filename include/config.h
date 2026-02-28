#pragma once
#include <math.h>
#include <functional>
#include "../src/structs.cpp"

const unsigned int WIDTH = 1920;
const unsigned int HEIGHT = 1080;
int OFFSET_HORIZONTAL = WIDTH / 2;
int OFFSET_VERTICAL = HEIGHT / 2;

double func(double x)
{
    return x * x;
}
using MyFuncScope = std::function<double(double)>;
std::vector<FunctionScope<double, double>> functions{
    // FunctionScope<double, double>([](double x)
    //                               { x/=3;return sin(x) * x * 3; }),
    FunctionScope<double, double>([](double x)
                                  { x/=5;return cos(x) * 100; }),
    // FunctionScope<double, double>([](double x)
    //    { return std::pow(x, 1.4) - HEIGHT / 4; }),  // try to use changing OFFSET
    // FunctionScope<double, double>([](double x)
                                //   { return 10000.0 / x; }),
    FunctionScope<double, double>(func),
    FunctionScope<double, double>([](double x)
                                  { return std::atan(x / 100) * 100; }),
    // FunctionScope<double, double>([](double x)
    //                               { return 10000.0 / (x > 100 ? x : 0); }),
    // FunctionScope<double, double>([](double x)
    //                               { return std::cbrt(std::pow(x, 1.5)); }),
    // FunctionScope<double, double>([](double x)
    //                               { return (int)x % 5 ? 0.0 / 0 : x; }),
    // FunctionScope<double, double>([](double x)
    //                               { return (int)x % 5 ? 1.0 / 0 : x; }),
};