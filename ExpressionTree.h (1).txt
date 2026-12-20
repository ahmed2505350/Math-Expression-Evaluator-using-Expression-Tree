#ifndef EXPRESSIONTREE_H
#define EXPRESSIONTREE_H

#include <string>

struct Node
{
    std::string value;
    Node* left;
    Node* right;
};

class ExpressionTree
{
public:
    int evaluate() const;

    std::string inorder() const;
    std::string preorder() const;
    std::string postorder() const;

private:
    Node* root;

    static int evaluate(const Node* node);

    static void inorder(const Node* node, std::string& out);
    static void preorder(const Node* node, std::string& out);
    static void postorder(const Node* node, std::string& out);
};

#endif
