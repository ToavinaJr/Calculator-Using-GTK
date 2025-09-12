#include "CalculatorLogic.h"
#include <sstream>
#include <cctype>
#include <stdexcept>
#include <stack>
#include <string>
#include <cmath>

// Définition des fonctions
int CalculatorLogic::precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

double CalculatorLogic::applyOperation(double a, double b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (std::abs(b) < 1e-10) throw std::runtime_error("Division by zero");
            return a / b;
    }
    return 0;
}

bool CalculatorLogic::isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

bool CalculatorLogic::canBeUnary(std::stack<char>& ops, std::stack<double>& values) {
    // Un opérateur peut être unaire s'il n'y a pas de valeur précédente
    // ou si le dernier opérateur est une parenthèse ouvrante ou un autre opérateur
    return values.empty() || 
           (!ops.empty() && (ops.top() == '(' || isOperator(ops.top())));
}

// Insert explicit multiplication for implicit cases: 2(3) -> 2*(3)
std::string CalculatorLogic::insertImplicitMultiplication(const std::string& expr) {
    std::string result;
    for (size_t i = 0; i < expr.size(); ++i) {
        result += expr[i];
        if (i + 1 < expr.size()) {
            char curr = expr[i];
            char next = expr[i + 1];
            // Ajouter multiplication implicite entre nombre et parenthèse
            if ((isdigit(curr) || curr == '.' || curr == ')') && next == '(')
                result += '*';
            // Ajouter multiplication implicite entre parenthèse et nombre
            if (curr == ')' && (isdigit(next) || next == '.'))
                result += '*';
        }
    }
    return result;
}

double CalculatorLogic::parseNumber(const std::string& expr, size_t& i) {
    double val = 0;
    double decimal = 0.1;
    bool hasDecimalPoint = false;
    
    // Partie entière
    while (i < expr.size() && isdigit(expr[i])) {
        val = val * 10 + (expr[i] - '0');
        ++i;
    }
    
    // Partie décimale
    if (i < expr.size() && expr[i] == '.') {
        hasDecimalPoint = true;
        ++i;
        while (i < expr.size() && isdigit(expr[i])) {
            val += (expr[i] - '0') * decimal;
            decimal *= 0.1;
            ++i;
        }
    }
    
    --i; // Retour en arrière car la boucle principale va incrémenter
    return val;
}

std::string CalculatorLogic::formatResult(double result) {
    // Vérifier si c'est un entier
    if (std::abs(result - std::round(result)) < 1e-10) {
        return std::to_string(static_cast<long long>(std::round(result)));
    } else {
        // Formater avec précision appropriée
        std::ostringstream oss;
        oss.precision(10);
        oss << std::noshowpoint << result;
        std::string str = oss.str();
        
        // Supprimer les zéros de fin pour les décimaux
        if (str.find('.') != std::string::npos) {
            str.erase(str.find_last_not_of('0') + 1);
            if (str.back() == '.') {
                str.pop_back();
            }
        }
        return str;
    }
}

std::string CalculatorLogic::evaluate(const std::string& expression) {
    if (expression.empty()) return "0";
    
    std::string expr = insertImplicitMultiplication(expression);
    std::stack<double> values;
    std::stack<char> ops;
    
    try {
        for (size_t i = 0; i < expr.size(); ++i) {
            char c = expr[i];
            
            // Ignorer les espaces
            if (isspace(c)) continue;
            
            // Si c'est un chiffre ou un point décimal, lire le nombre complet
            if (isdigit(c) || c == '.') {
                double val = parseNumber(expr, i);
                values.push(val);
            }
            // Parenthèse ouvrante
            else if (c == '(') {
                ops.push(c);
            }
            // Parenthèse fermante
            else if (c == ')') {
                while (!ops.empty() && ops.top() != '(') {
                    if (values.size() < 2) throw std::runtime_error("Syntax Error");
                    double b = values.top(); values.pop();
                    double a = values.top(); values.pop();
                    char op = ops.top(); ops.pop();
                    values.push(applyOperation(a, b, op));
                }
                if (ops.empty()) throw std::runtime_error("Mismatched parentheses");
                ops.pop(); // Enlever la '('
            }
            // Gestion spéciale pour les opérateurs + et - unaires au début ou après ( ou opérateur
            else if ((c == '+' || c == '-') && (i == 0 || expr[i-1] == '(' || isOperator(expr[i-1]))) {
                if (c == '-') {
                    // Lire le nombre suivant et l'inverser
                    ++i;
                    while (i < expr.size() && isspace(expr[i])) ++i;
                    
                    if (i < expr.size() && (isdigit(expr[i]) || expr[i] == '.')) {
                        double val = parseNumber(expr, i);
                        values.push(-val);
                    }
                    else if (i < expr.size() && expr[i] == '(') {
                        // Cas comme -(3+2), traiter comme 0-(3+2)
                        values.push(0);
                        ops.push('-');
                        --i; // Revenir pour traiter la parenthèse
                    }
                    else {
                        throw std::runtime_error("Syntax Error");
                    }
                }
                // Pour +, ignorer (ne rien faire)
            }
            // Opérateurs binaires
            else if (isOperator(c)) {
                while (!ops.empty() && ops.top() != '(' && 
                       precedence(ops.top()) >= precedence(c)) {
                    if (values.size() < 2) throw std::runtime_error("Syntax Error");
                    double b = values.top(); values.pop();
                    double a = values.top(); values.pop();
                    char op = ops.top(); ops.pop();
                    values.push(applyOperation(a, b, op));
                }
                ops.push(c);
            }
            else {
                throw std::runtime_error("Invalid character");
            }
        }

        // Traiter les opérateurs restants
        while (!ops.empty()) {
            if (ops.top() == '(') throw std::runtime_error("Mismatched parentheses");
            if (values.size() < 2) throw std::runtime_error("Syntax Error");
            double b = values.top(); values.pop();
            double a = values.top(); values.pop();
            char op = ops.top(); ops.pop();
            values.push(applyOperation(a, b, op));
        }

        if (values.size() != 1) throw std::runtime_error("Syntax Error");
        
        double result = values.top();
        return formatResult(result);
        
    } catch (const std::exception& e) {
        return "Erreur";
    }
}