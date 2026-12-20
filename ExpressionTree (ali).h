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
    ExpressionTree(const ExpressionTree&) = delete;
    ExpressionTree& operator=(const ExpressionTree&) = delete;

    void buildTree(const std::string& expression);

    bool wasPostfix() const { return lastWasPostfix; }

    const Node* getRoot() const { return root; }

private:
    Node* root;
    bool lastWasPostfix;

    static bool isPostfix(
        const std::string parts[], int count);

    static int infixToPostfix(
        const std::string parts[],
        int count,
        std::string output[]);

    static Node* buildFromPostfix(
        const std::string expression[],
        int count);
};

#endif
