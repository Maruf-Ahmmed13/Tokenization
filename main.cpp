#include <iostream>
#include <fstream>
using namespace std;

bool isDelimiter(char ch) {
    return (ch == ' ' || ch == '+' || ch == '-' || ch == '*' ||
            ch == '/' || ch == ',' || ch == ';' || ch == '>' ||
            ch == '<' || ch == '=' || ch == '(' || ch == ')' ||
            ch == '[' || ch == ']' || ch == '{' || ch == '}');
}
bool isOperator(char ch) {
    return (ch == '+' || ch == '-' || ch == '*' ||
            ch == '/' || ch == '>' || ch == '<' || ch == '=');
}
bool isKeyword(const string& str) {
    const string keywords[] = {
        "if", "else", "while", "do", "break", "continue", "int",
        "double", "float", "return", "char", "case", "sizeof",
        "long", "short", "typedef", "switch", "unsigned", "void",
        "static", "struct", "goto", "main", "string"
    };
    for (const string& keyword : keywords) {
        if (str == keyword)
            return true;
    }
    return false;
}
bool isInteger(const string& str) {
    if (str.empty()) return false;
    for (char ch : str) {
        if (ch == ' ') continue;
        if (ch < '0' || ch > '9') return false;
    }
    return true;
}
bool isRealNumber(const string& str) {
    bool hasDecimal = false;
    if (str.empty()) return false;
    for (char ch : str) {
        if (ch == ' ') continue;
        if (ch == '.') {
            if (hasDecimal) return false;
            hasDecimal = true;
        } else if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return hasDecimal;
}
bool isValidIdentifier(const string& str) {
    if (str.empty()) return false;
    if (!(isalpha(str[0]) || str[0] == '_')) return false;
    for (size_t i = 1; i < str.size(); i++) {
        if (!(isalnum(str[i]) || str[i] == '_'))
            return false;
    }
    return true;
}
void classifyToken(const string& token) {
    if (token.empty()) return;
    if (isKeyword(token))
        cout << "'" << token << "' -> Keyword\n";
    else if (isInteger(token))
        cout << "'" << token << "' -> Integer Constant\n";
    else if (isRealNumber(token))
        cout << "'" << token << "' -> Real Number\n";
    else if (isValidIdentifier(token))
        cout << "'" << token << "' -> Valid Identifier\n";
    else
        cout << "'" << token << "' -> Invalid Identifier\n";
}

int main() {
    string filepath = "D:\\Summer 25\\Compiler Design\\Lab\\Lab-02\\Lab-03 .txt";
    ifstream file(filepath.c_str());
    if (!file) {
        cerr << "Error: Cannot open file '" << filepath << "'\n";
        return 1;
    }
    string line;
    while (getline(file, line)) {
        string token = "";
        for (size_t i = 0; i <= line.size(); i++) {
            char ch = (i < line.size()) ? line[i] : ' ';

            if (!isDelimiter(ch)) {
                token += ch;
            } else {
                if (!token.empty()) {
                    classifyToken(token);
                    token = "";
                }
                if (isOperator(ch)) {
                    cout << "'" << ch << "' -> Operator\n";
                } else if (ch != ' ' && ch != '\n' && ch != '\r') {
                    cout << "'" << ch << "' -> Delimiter\n";
                }
            }
        }
    }

    file.close();
    return 0;
}
