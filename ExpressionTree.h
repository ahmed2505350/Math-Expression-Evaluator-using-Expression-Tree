#ifndef EXPRESSIONTREE_H
#define EXPRESSIONTREE_H

#include <string>

struct Node
{
    std::string value;
    Node* left;
    Node* right;

    explicit Node(const std::string& v, Node* l = nullptr, Node* r = nullptr)
        : value(v), left(l), right(r) {
    }
};

class ExpressionTree
{
public:
    ExpressionTree();
    ~ExpressionTree();

    void clear();

private:
    Node* root;
    bool lastWasPostfix;

    static const int MAX_PARTS = 100;

    static bool isNumber(const std::string& value);
    static bool isOperator(const std::string& value);
    static bool isUnary(const std::string& value);
    static bool isRightAssociative(const std::string& value);
    static int precedence(const std::string& value);

    static int splitExpression(
        const std::string& expression,
        std::string parts[]);

    static int markUnary(
        const std::string parts[],
        int count,
        std::string result[]);

    static void destroy(Node* node);
};

#endif
