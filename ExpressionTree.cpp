#include "ExpressionTree.h"

#include <cctype>
#include <stdexcept>

static const std::string NEG = "~";

ExpressionTree::ExpressionTree()
    : root(nullptr), lastWasPostfix(false)
{
}

ExpressionTree::~ExpressionTree()
{
    clear();
}

void ExpressionTree::clear()
{
    destroy(root);
    root = nullptr;
}

void ExpressionTree::destroy(Node* node)
{
    if (!node) return;

    destroy(node->left);
    destroy(node->right);

    delete node;
}

bool ExpressionTree::isNumber(const std::string& value)
{
    return !value.empty() &&
        std::isdigit(static_cast<unsigned char>(value[0]));
}

bool ExpressionTree::isOperator(const std::string& value)
{
    return value == "+" || value == "-" ||
        value == "*" || value == "/" ||
        value == "%" || value == "^" ||
        value == NEG;
}

bool ExpressionTree::isUnary(const std::string& value)
{
    return value == NEG;
}

bool ExpressionTree::isRightAssociative(const std::string& value)
{
    return value == "^" || value == NEG;
}

int ExpressionTree::precedence(const std::string& value)
{
    if (value == "+" || value == "-")
        return 1;

    if (value == "*" || value == "/" || value == "%")
        return 2;

    if (value == NEG)
        return 3;

    if (value == "^")
        return 4;

    return 0;
}

int ExpressionTree::splitExpression(
    const std::string& expression,
    std::string parts[])
{
    int count = 0;
    int i = 0;

    while (i < (int)expression.length())
    {
        char c = expression[i];

        if (std::isspace(static_cast<unsigned char>(c)))
        {
            i++;
        }
        else if (std::isdigit(static_cast<unsigned char>(c)))
        {
            std::string number;

            while (i < (int)expression.length() &&
                std::isdigit(static_cast<unsigned char>(expression[i])))
            {
                number += expression[i];
                i++;
            }

            if (count >= MAX_PARTS)
                throw std::runtime_error("Expression is too long");

            parts[count] = number;
            count++;
        }
        else if (c == '(' || c == ')' || c == '+' ||
            c == '-' || c == '*' || c == '/' ||
            c == '%' || c == '^')
        {
            if (count >= MAX_PARTS)
                throw std::runtime_error("Expression is too long");

            parts[count] = std::string(1, c);
            count++;
            i++;
        }
        else
        {
            throw std::runtime_error("Invalid character");
        }
    }

    if (count == 0)
        throw std::runtime_error("Empty expression");

    return count;
}

int ExpressionTree::markUnary(
    const std::string parts[],
    int count,
    std::string result[])
{
    int resultCount = 0;

    for (int i = 0; i < count; i++)
    {
        bool unaryPosition = resultCount == 0 ||
            result[resultCount - 1] == "(" ||
            isOperator(result[resultCount - 1]);

        if (unaryPosition && parts[i] == "-")
        {
            result[resultCount] = NEG;
            resultCount++;
        }
        else if (unaryPosition && parts[i] == "+")
        {
            continue;
        }
        else
        {
            result[resultCount] = parts[i];
            resultCount++;
        }
    }

    return resultCount;
}
