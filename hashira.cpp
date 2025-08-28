#include <bits/stdc++.h>
#include "nlohmann/json.hpp"
using namespace std;
using json = nlohmann::json;

string multiplyStringByInt(const string& number, int base) {
    string result;
    int carry = 0;
    for (int i = number.size() - 1; i >= 0; i--) {
        int product = (number[i] - '0') * base + carry;
        result.push_back((product % 10) + '0');
        carry = product / 10;
    }
    while (carry) {
        result.push_back((carry % 10) + '0');
        carry /= 10;
    }
    reverse(result.begin(), result.end());
    return result;
}

string addIntToString(const string& number, int digit) {
    string result = number;
    int i = result.size() - 1, carry = digit;
    while (i >= 0 && carry) {
        int sum = (result[i] - '0') + carry;
        result[i] = (sum % 10) + '0';
        carry = sum / 10;
        i--;
    }
    if (carry) result.insert(result.begin(), carry + '0');
    return result;
}

string convertToDecimalString(const string& value, int base) {
    string result = "0";
    for (char ch : value) {
        int digit;
        if (isdigit(ch)) digit = ch - '0';
        else digit = tolower(ch) - 'a' + 10;
        if (digit >= base) throw runtime_error("Invalid digit for base");
        result = multiplyStringByInt(result, base);
        result = addIntToString(result, digit);
    }
    return result;
}

long double stringToLongDouble(const string& numStr) {
    long double result = 0.0;
    for (char c : numStr) {
        result = result * 10 + (c - '0');
    }
    return result;
}

vector<long double> lagrangeInterpolation(const vector<long double>& xPoints, const vector<long double>& yPoints) {
    int total = xPoints.size();
    vector<long double> polynomialCoeffs(total, 0.0);

    for (int i = 0; i < total; i++) {
        vector<long double> tempTerm = {1.0};
        long double denom = 1.0;

        for (int j = 0; j < total; j++) {
            if (i == j) continue;
            vector<long double> newTerm(tempTerm.size() + 1, 0.0);
            for (int k = 0; k < tempTerm.size(); k++) {
                newTerm[k] += -xPoints[j] * tempTerm[k];
                newTerm[k + 1] += tempTerm[k];
            }
            tempTerm = newTerm;
            denom *= (xPoints[i] - xPoints[j]);
        }

        for (int k = 0; k < tempTerm.size(); k++) {
            polynomialCoeffs[k] += tempTerm[k] * (yPoints[i] / denom);
        }
    }
    return polynomialCoeffs;
}

int main() {
    ifstream file("xyz.json");
    json inputJson;
    file >> inputJson;

    int totalKeys = inputJson["keys"]["n"];
    int requiredKeys = inputJson["keys"]["k"];

    vector<long double> xValues, yValues;

    for (int i = 1; i <= totalKeys; i++) {
        string keyIndex = to_string(i);
        if (!inputJson.contains(keyIndex)) continue;

        int base = stoi(inputJson[keyIndex]["base"].get<string>());
        string value = inputJson[keyIndex]["value"].get<string>();

        string decimalString = convertToDecimalString(value, base);
        long double yNumber = stringToLongDouble(decimalString);

        xValues.push_back(i);
        yValues.push_back(yNumber);
    }

    vector<long double> xSubset(xValues.begin(), xValues.begin() + requiredKeys);
    vector<long double> ySubset(yValues.begin(), yValues.begin() + requiredKeys);

    vector<long double> coeffs = lagrangeInterpolation(xSubset, ySubset);

    cout << fixed << setprecision(0);
    cout << coeffs[0] << endl;
    return 0;
}
