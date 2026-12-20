#include "ExpressionTree.h"

#include <cctype>
#include <stdexcept>

static std::string display(const std::string& value)
{
    return value == "~" ? "-" : value;
}

int ExpressionTree::evaluate() const
{
    if (!root)
        throw std::runtime_error("Tree is empty");

    return evaluate(root);
}

int ExpressionTree::evaluate(const Node* node)
{
    if (!node)
        throw std::runtime_error("Invalid expression tree");

    if (!node->value.empty() &&
        std::isdigit(static_cast<unsigned char>(node->value[0])))
    {
        try
        {
            return std::stoi(node->value);
        }
        catch (const std::out_of_range&)
        {
            throw std::runtime_error("Number too large");
        }
    }

    if (node->value == "~")
        return -evaluate(node->right);

    int a = evaluate(node->left);
    int b = evaluate(node->right);

    std::string op = node->value;

    if (op == "+") return a + b;
    if (op == "-") return a - b;
    if (op == "*") return a * b;

    if (op == "/")
    {
        if (b == 0)
            throw std::runtime_error("Division by zero");

        return a / b;
    }

    if (op == "%")
    {
        if (b == 0)
            throw std::runtime_error("Modulo by zero");

        return a % b;
    }

    if (op == "^")
    {
        if (b < 0)
            throw std::runtime_error("Negative exponent");

        int result = 1;

        for (int i = 0; i < b; i++)
            result *= a;

        return result;
    }

    throw std::runtime_error("Unknown operator");
}

std::string ExpressionTree::inorder() const
{
    std::string result;
    inorder(root, result);
    return result;
}

void ExpressionTree::inorder(const Node* node, std::string& out)
{
    if (!node) return;

    bool leaf = !node->left && !node->right;

    if (!leaf) out += "(";

    inorder(node->left, out);

    out += display(node->value);

    inorder(node->right, out);

    if (!leaf) out += ")";
}

std::string ExpressionTree::preorder() const
{
    std::string result;
    preorder(root, result);
    return result;
}

void ExpressionTree::preorder(const Node* node, std::string& out)
{
    if (!node) return;

    out += display(node->value) + " ";

    preorder(node->left, out);
    preorder(node->right, out);
}

std::string ExpressionTree::postorder() const
{
    std::string result;
    postorder(root, result);
    return result;
}

void ExpressionTree::postorder(const Node* node, std::string& out)
{
    if (!node) return;

    postorder(node->left, out);
    postorder(node->right, out);

    out += display(node->value) + " ";
}
