#include <iostream>
#include <stack>
#include <vector>
#include <unordered_map>
#include <sstream>
#include <regex>

using namespace std;

struct Instruction {
    string result;
    string op1;
    string op;
    string op2;

    string toString() const {
        if (op.empty())
            return result + " = " + op1;
        else
            return result + " = " + op1 + " " + op + " " + op2;
    }
};

class TACGenerator {
private:
    int tempCount = 1;
    vector<Instruction> code;
    vector<Instruction> optimized;

    string newTemp() {
        return "t" + to_string(tempCount++);
    }

    int precedence(char op) {
        if (op == '+' || op == '-') return 1;
        if (op == '*' || op == '/') return 2;
        return 0;
    }

    vector<string> infixToPostfix(const string& expr) {
        stack<char> st;
        vector<string> output;
        regex token_regex("[A-Za-z0-9]+|[+\\-*/()]");
        auto tokens_begin = sregex_iterator(expr.begin(), expr.end(), token_regex);
        auto tokens_end = sregex_iterator();

        for (auto i = tokens_begin; i != tokens_end; ++i) {
            string token = (*i).str();
            if (isalnum(token[0])) {
                output.push_back(token);
            } else if (token == "(") {
                st.push('(');
            } else if (token == ")") {
                while (!st.empty() && st.top() != '(') {
                    output.push_back(string(1, st.top()));
                    st.pop();
                }
                if (!st.empty()) st.pop();
            } else {
                while (!st.empty() && precedence(st.top()) >= precedence(token[0])) {
                    output.push_back(string(1, st.top()));
                    st.pop();
                }
                st.push(token[0]);
            }
        }
        while (!st.empty()) {
            output.push_back(string(1, st.top()));
            st.pop();
        }
        return output;
    }

public:
    void generate(const string& expression) {
        string expr = regex_replace(expression, regex("\\s+"), "");
        size_t eqPos = expr.find('=');
        if (eqPos == string::npos) return;

        string left = expr.substr(0, eqPos);
        string right = expr.substr(eqPos + 1);
        vector<string> postfix = infixToPostfix(right);
        stack<string> s;

        for (const string& token : postfix) {
            if (isalnum(token[0])) {
                s.push(token);
            } else {
                string op2 = s.top(); s.pop();
                string op1 = s.top(); s.pop();
                string t = newTemp();
                code.push_back({t, op1, token, op2});
                s.push(t);
            }
        }
        code.push_back({left, s.top(), "", ""});
    }

    void optimize() {
        unordered_map<string, string> seen;
        for (auto& instr : code) {
            string expr = instr.op1 + instr.op + instr.op2;
            if (!instr.op.empty() && seen.count(expr)) {
                optimized.push_back({instr.result, seen[expr], "", ""});
            } else {
                optimized.push_back(instr);
                if (!instr.op.empty())
                    seen[expr] = instr.result;
            }
        }
    }

    void show() {
        cout << "=== Código Intermedio (TAC) ===" << endl;
        for (auto& instr : code)
            cout << instr.toString() << endl;

        cout << "\n=== Código Optimizado ===" << endl;
        for (auto& instr : optimized)
            cout << instr.toString() << endl;
    }
};

int main() {
    TACGenerator gen;
    gen.generate("x = a + b * c");
    gen.generate("y = a + b * c");
    gen.optimize();
    gen.show();
    return 0;
}
