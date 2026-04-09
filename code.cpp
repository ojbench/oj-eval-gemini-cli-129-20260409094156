#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

struct Variable {
    string type;
    string value;
};

vector<unordered_map<string, Variable>> scopes;

Variable* find_variable(const string& name) {
    for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
        auto var_it = it->find(name);
        if (var_it != it->end()) {
            return &(var_it->second);
        }
    }
    return nullptr;
}

bool is_valid_int(const string& s) {
    if (s.empty()) return false;
    size_t start = 0;
    if (s[0] == '-') {
        if (s.length() == 1) return false;
        start = 1;
    }
    for (size_t i = start; i < s.length(); ++i) {
        if (!isdigit(s[i])) return false;
    }
    return true;
}

bool is_valid_string(const string& s) {
    if (s.length() < 2) return false;
    if (s.front() != '"' || s.back() != '"') return false;
    return true;
}

vector<string> parse_line(const string& line) {
    vector<string> tokens;
    string current;
    bool in_quotes = false;
    for (char c : line) {
        if (c == '"') {
            in_quotes = !in_quotes;
            current += c;
        } else if (c == ' ' && !in_quotes) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current += c;
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

string add_values(const string& type, const string& v1, const string& v2) {
    if (type == "int") {
        long long sum = stoll(v1) + stoll(v2);
        return to_string(sum);
    } else {
        string s1 = v1.substr(1, v1.length() - 2);
        string s2 = v2.substr(1, v2.length() - 2);
        return '"' + s1 + s2 + '"';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    if (!getline(cin, line)) return 0;
    
    if (!line.empty() && line.back() == '\r') line.pop_back();
    
    int n = 0;
    try {
        n = stoi(line);
    } catch (...) {
        return 0;
    }

    scopes.push_back(unordered_map<string, Variable>());

    for (int i = 0; i < n; ++i) {
        if (!getline(cin, line)) break;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) {
            i--;
            continue;
        }

        vector<string> tokens = parse_line(line);
        if (tokens.empty()) {
            i--;
            continue;
        }

        string cmd = tokens[0];
        bool valid = true;

        if (cmd == "Indent") {
            if (tokens.size() != 1) {
                valid = false;
            } else {
                scopes.push_back(unordered_map<string, Variable>());
            }
        } else if (cmd == "Dedent") {
            if (tokens.size() != 1) {
                valid = false;
            } else if (scopes.size() <= 1) {
                valid = false;
            } else {
                scopes.pop_back();
            }
        } else if (cmd == "Declare") {
            if (tokens.size() != 4) {
                valid = false;
            } else {
                string type = tokens[1];
                string name = tokens[2];
                string value = tokens[3];

                if (type != "int" && type != "string") {
                    valid = false;
                } else if (scopes.back().count(name) > 0) {
                    valid = false;
                } else if (type == "int" && !is_valid_int(value)) {
                    valid = false;
                } else if (type == "string" && !is_valid_string(value)) {
                    valid = false;
                } else {
                    scopes.back()[name] = {type, value};
                }
            }
        } else if (cmd == "Add") {
            if (tokens.size() != 4) {
                valid = false;
            } else {
                string result = tokens[1];
                string v1 = tokens[2];
                string v2 = tokens[3];

                Variable* var_res = find_variable(result);
                Variable* var_v1 = find_variable(v1);
                Variable* var_v2 = find_variable(v2);

                if (!var_res || !var_v1 || !var_v2) {
                    valid = false;
                } else if (var_res->type != var_v1->type || var_res->type != var_v2->type) {
                    valid = false;
                } else {
                    var_res->value = add_values(var_res->type, var_v1->value, var_v2->value);
                }
            }
        } else if (cmd == "SelfAdd") {
            if (tokens.size() != 3) {
                valid = false;
            } else {
                string name = tokens[1];
                string value = tokens[2];

                Variable* var = find_variable(name);
                if (!var) {
                    valid = false;
                } else if (var->type == "int" && !is_valid_int(value)) {
                    valid = false;
                } else if (var->type == "string" && !is_valid_string(value)) {
                    valid = false;
                } else {
                    var->value = add_values(var->type, var->value, value);
                }
            }
        } else if (cmd == "Print") {
            if (tokens.size() != 2) {
                valid = false;
            } else {
                string name = tokens[1];
                Variable* var = find_variable(name);
                if (!var) {
                    valid = false;
                } else {
                    if (var->type == "int") {
                        cout << name << ":" << var->value << "\n";
                    } else {
                        string s = var->value.substr(1, var->value.length() - 2);
                        cout << name << ":" << s << "\n";
                    }
                }
            }
        } else {
            valid = false;
        }

        if (!valid) {
            cout << "Invalid operation\n";
        }
    }

    return 0;
}
