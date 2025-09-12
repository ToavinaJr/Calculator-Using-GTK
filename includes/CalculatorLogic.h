#ifndef CALCULATORLOGIC_H
#define CALCULATORLOGIC_H
#include <string>
#include <stack>

class CalculatorLogic {
public:
    std::string evaluate(const std::string& expression);
    
private:
    int precedence(char op);
    double applyOperation(double a, double b, char op);
    bool isOperator(char c);
    bool canBeUnary(std::stack<char>& ops, std::stack<double>& values);
    std::string insertImplicitMultiplication(const std::string& expr);
    double parseNumber(const std::string& expr, size_t& i);
    std::string formatResult(double result);
};

#endif