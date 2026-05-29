#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>
using namespace std;

string readFile(const string& filename) {
    ifstream file(filename);
    string text;
    string line;
    while (getline(file, line)) {
        text += line;
    }
    return text;
}

void writeFile(const string& filename, const string& text) {
    ofstream file(filename);
    file << text;
}

vector<int> getNumbers(const string& text) {
    vector<int> numbers;
    string current = "";
    for (int i = 0; i < text.size(); i++) {
        if (isdigit(text[i])) {
            current += text[i];
        } else {
            if (!current.empty()) {
                numbers.push_back(stoi(current));
                current = "";
            }
        }
    }
    if (!current.empty()) {
        numbers.push_back(stoi(current));
    }
    return numbers;
}

string getStrategy(const string& text) {
    size_t pos = text.find("\"strategy\"");
    size_t first = text.find("\"", pos + 10);
    size_t second = text.find("\"", first + 1);
    return text.substr(first + 1, second - first - 1);
}

bool found = false;
vector<int> bestResult;
int bestScore = INT_MAX;

bool solveMAX(int index, int amount, vector<int>& values, vector<int>& counts, vector<int>& current) {
    if (amount == 0) {
        return true;
    }
    if (index == values.size()) {
        return false;
    }
    int value = values[index];
    int maxTake = min(counts[index], amount / value);
    for (int take = maxTake; take >= 0; take--) {
        current[index] = take;
        if (solveMAX(index + 1,amount - take * value, values, counts, current)){
            return true;
        }
    }
    current[index] = 0;
    return false;
}

bool solveMIN(int index, int amount, vector<int>& values, vector<int>& counts, vector<int>& current) {
    if (amount == 0) {
        return true;
    }
    if (index == values.size()) {
        return false;
    }
    int value = values[index];
    int maxTake = min(counts[index], amount / value);
    for (int take = 0; take <= maxTake; take++) {
        current[index] = take;
        if (solveMIN(index + 1, amount - take * value, values, counts,current)) {
            return true;
        }
    }
    current[index] = 0;
    return false;
}

void solveUNIFORM(int index, int amount, vector<int>& values,vector<int>& counts, vector<int>& current) {
    if (amount == 0) {
        int mn = INT_MAX;
        int mx = INT_MIN;
        for (int x : current) {
            mn = min(mn, x);
            mx = max(mx, x);
        }
        int score = mx - mn;
        if (score < bestScore) {
            bestScore = score;
            bestResult = current;
            found = true;
        }
        return;
    }
    if (index == values.size()) {
        return;
    }
    int value = values[index];
    int maxTake = min(counts[index], amount / value);
    int avg = amount / value / (values.size() - index);
    int left = max(0, avg - 5);
    int right = min(maxTake, avg + 5);
    for (int take = left; take <= right; take++) {
        current[index] = take;
        solveUNIFORM(index + 1, amount - take * value, values, counts, current);
    }
    current[index] = 0;
}

int main() {
    string text = readFile("input.json");
    vector<int> numbers = getNumbers(text);
    string strategy = getStrategy(text);
    int amount = numbers[numbers.size() - 1];
    vector<pair<int, int>> wallet;
    for (int i = 0; i < numbers.size() - 1; i += 2) {
        wallet.push_back({numbers[i], numbers[i + 1]});
    }
    if (strategy == "MAX" || strategy == "UNIFORM") {
        sort(wallet.begin(), wallet.end(), greater<pair<int, int>>());
    } else {
        sort(wallet.begin(), wallet.end());
    }
    vector<int> values;
    vector<int> counts;
    for (auto& x : wallet) {
        values.push_back(x.first);
        counts.push_back(x.second);
    }
    vector<int> result(values.size(), 0);
    bool ok = false;
    if (strategy == "MAX") {
        ok = solveMAX(0, amount, values, counts, result);
    } 
    else if (strategy == "MIN") {
        ok = solveMIN(0, amount, values, counts, result);
    } 
    else if (strategy == "UNIFORM") {
        solveUNIFORM(0, amount, values, counts, result);
        if (found) {
            result = bestResult;
            ok = true;
        }
    }
    string output = "[\n{\n\"dispense\": [";
    if (ok) {
        bool first = true;
        for (int i = 0; i < values.size(); i++) {
            if (result[i] > 0) {
                if (!first) {
                    output += ", ";
                }
                output += "[" +
                          to_string(values[i]) +
                          ", " +
                          to_string(result[i]) +
                          "]";
                first = false;
            }
        }
    }
    output += "]\n}\n]";
    writeFile("output.json", output);
    return 0;
}