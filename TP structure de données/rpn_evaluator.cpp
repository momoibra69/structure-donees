#include <iostream>
#include <stack>
#include <string>
#include <cctype>

int evaluateRPN(const std::string &expression)
{
    std::stack<int> stk;
    for (char ch : expression)
    {
        if (std::isdigit(ch))
        {
            stk.push(ch - '0');
        }
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/')
        {
            if (stk.size() < 2)
            {
                throw std::invalid_argument("Invalid expression: not enough operands");
            }
            int b = stk.top();
            stk.pop();
            int a = stk.top();
            stk.pop();
            int result;
            switch (ch)
            {
            case '+':
                result = a + b;
                break;
            case '-':
                result = a - b;
                break;
            case '*':
                result = a * b;
                break;
            case '/':
                if (b == 0)
                    throw std::invalid_argument("Division by zero");
                result = a / b;
                break;
            }
            stk.push(result);
        }
        else if (ch != ' ')
        {
            throw std::invalid_argument("Invalid character in expression");
        }
    }
    if (stk.size() != 1)
    {
        throw std::invalid_argument("Invalid expression: too many operands");
    }
    return stk.top();
}

int main()
{
    std::string expr;
    std::cout << "Enter RPN expression: ";
    std::getline(std::cin, expr);
    try
    {
        int result = evaluateRPN(expr);
        std::cout << "Result: " << result << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << "Error: " << e.what() << std::endl;
    }
    return 0;
}