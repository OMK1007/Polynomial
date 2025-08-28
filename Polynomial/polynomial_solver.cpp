#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include "json.hpp"

// Use the nlohmann namespace for JSON parsing
using json = nlohmann::json;

// A structure to hold the decoded roots (x, y)
struct Point {
    long long x;
    long long y;
};

// Function to convert a value from a given base to base 10
long long baseToDec(const std::string& value, int base) {
    long long result = 0;
    long long power = 1;
    for (int i = value.length() - 1; i >= 0; i--) {
        int digit;
        if (value[i] >= '0' && value[i] <= '9') {
            digit = value[i] - '0';
        } else if (value[i] >= 'a' && value[i] <= 'f') {
            digit = value[i] - 'a' + 10;
        } else if (value[i] >= 'A' && value[i] <= 'Z') {
            digit = value[i] - 'A' + 10;
        } else {
            // Handle other characters if necessary
            digit = 0;
        }
        result += digit * power;
        power *= base;
    }
    return result;
}

// Lagrange Interpolation to find f(0) which is our constant 'c'
long long lagrangeInterpolation(const std::vector<Point>& points) {
    long double sum = 0.0;

    for (size_t i = 0; i < points.size(); ++i) {
        long double term = points[i].y;
        for (size_t j = 0; j < points.size(); ++j) {
            if (i != j) {
                term = term * (0.0 - points[j].x) / (points[i].x - points[j].x);
            }
        }
        sum += term;
    }

    return static_cast<long long>(round(sum));
}

int main() {
    std::cout << "Polynomial Interpolation Solver" << std::endl;
    std::cout << "===============================" << std::endl;
    
    // 1. Read the Test Case (Input) from a separate JSON file
    std::ifstream inputFile("input.json");
    if (!inputFile.is_open()) {
        std::cerr << "Error opening input.json" << std::endl;
        return 1;
    }

    json data;
    inputFile >> data;

    // Extract the minimum number of roots required
    int n = data["keys"]["n"];
    int k = data["keys"]["k"];
    
    std::cout << "n (number of roots): " << n << std::endl;
    std::cout << "k (minimum roots needed): " << k << std::endl;
    std::cout << "Polynomial degree: " << (k - 1) << std::endl;
    std::cout << std::endl;

    std::vector<Point> points;

    // 2. Decode the Y Values
    int count = 0;
    for (auto& item : data.items()) {
        if (item.key() != "keys" && count < k) {
            Point p;
            p.x = std::stoll(item.key());
            std::string base_str = item.value()["base"];
            std::string value_str = item.value()["value"];
            int base = std::stoi(base_str);
            p.y = baseToDec(value_str, base);
            points.push_back(p);
            
            std::cout << "Root " << p.x << ": x=" << p.x << ", y=" << p.y 
                     << " (decoded from base " << base << " value: " << value_str << ")" << std::endl;
            
            count++;
        }
    }

    std::cout << std::endl;
    std::cout << "Successfully decoded " << points.size() << " roots" << std::endl;
    std::cout << std::endl;

    // 3. Find the Secret (C)
    long long secret_c = lagrangeInterpolation(points);

    std::cout << "Polynomial Interpolation Results:" << std::endl;
    std::cout << "=================================" << std::endl;
    std::cout << "Using " << points.size() << " points for interpolation" << std::endl;
    std::cout << "The calculated secret (c) is: " << secret_c << std::endl;
    
    // Additional verification: show what f(0) represents
    std::cout << std::endl;
    std::cout << "Explanation:" << std::endl;
    std::cout << "f(0) = " << secret_c << " represents the constant term 'c' in the polynomial" << std::endl;
    std::cout << "This is the SECRET C value we were looking for!" << std::endl;

    return 0;
}
