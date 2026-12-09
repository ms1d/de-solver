#include <list>
#include <map>
#include <string>
#include <stack>
#include <queue>
#include <algorithm>

std::queue<std::string> shunting_yard_encoding() {
	// TODO: don't hardcode, accept general format/shape
    std::string equation = "y' + y = sin(1)";

	// TODO: implement as static containers, so they are initialised once
	// and reset on every function call this reduces allocations, improving speed
    std::stack<std::string> Operator_stack = {};
    std::queue<std::string> Output_queue = {};
    // a finds the position of the apostrophe
    int a = static_cast<int>(equation.find('\''));
    // b finds the position of the un-differentiated y after the apostrophe
    int b = static_cast<int>(equation.find('y',a));

    std::list<char> operators = { '+', '-', '/', '*', '(' };
	// TODO: make constexpr for speed
    std::map<char, int> precedences;
    precedences.insert(std::pair<char, int>('+', 1));
    precedences.insert(std::pair<char, int>('-', 1));
    precedences.insert(std::pair<char, int>('*', 2));
    precedences.insert(std::pair<char, int>('/', 2));
    precedences.insert(std::pair<char, int>('^', 3));

	// TODO: make constexpr for speed
    std::list<std::string> mathfunc = {
        "sin","cos","tan","asin","acos","atan",
        "sinh","cosh","tanh","asinh","acosh","atanh",
        "log","ln"};

    const std::string yClause = equation.substr(a,b-a+1);
    std::string value;
    for(char c: yClause){
        // Digits and x
        if (isdigit(c)) {
            if (value.empty() && c!='0') {
                value = c;
            } else if (isdigit(value.back())){
                value += c;
            }
        }
        else if (c == 'x') {
            value += c;
            Output_queue.emplace(value);
            value = "";
        }
        else if (isdigit(value.back()) || value.back()=='x') {
            Output_queue.emplace(value);
            value = "";
        }
        // Basic Mathematical Operators
        for (const char letter : operators) {
            if (c == letter) {
                while (precedences[letter] < precedences[Operator_stack.top()[0]]) {
                    Output_queue.emplace(Operator_stack.top());
                    Operator_stack.pop();
                }
                Operator_stack.emplace(&c);
            }
        }
        // Right Bracket
        if (c == ')') {
            value = Operator_stack.top();
            while (value != "(" && !Operator_stack.empty()) {
                Operator_stack.pop();
                Output_queue.push(value);
                value = Operator_stack.top();
            }
            value = "";
        }
        // Hyperbolic and Trigonometric Functions
        if (isalpha(c) && value.empty() && c!='x') {
            value = c;
        } else if (isalpha(value.back()) && isalpha(c) && c!='x') {
            value = c + value;
        } else if (isalpha(value.back())) {
            //Below is similar to "mathfunc.contains(value)"
            if (find(mathfunc.begin(), mathfunc.end(), value) != mathfunc.end()) {
                Output_queue.emplace(value);
            }
            value = "";
        }
    };
    while (!Operator_stack.empty()) {
        Output_queue.emplace(Operator_stack.top());
        Operator_stack.pop();
    }
    return Output_queue;
}
