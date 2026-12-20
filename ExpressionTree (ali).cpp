#include "ExpressionTree.h"

#include <stack>
#include <stdexcept>

static const std::string NEG = "~";

bool ExpressionTree::isPostfix(
    const std::string parts[], int count)
{
    if (count < 3)
        return false;

    for (int i = 0; i < count; i++)
    {
        if (parts[i] == "(" || parts[i] == ")")
            return false;
    }

    return isOperator(parts[count - 1]);
}

int ExpressionTree::infixToPostfix(
    const std::string parts[],
    int count,
    std::string output[])
{
    std::stack<std::string> ops;

    int outputCount = 0;
    bool expectOperand = true;

    for (int i = 0; i < count; i++)
    {
        std::string current = parts[i];

        if (isNumber(current))
        {
            if (!expectOperand)
                throw std::runtime_error("Missing operator");

            output[outputCount] = current;
            outputCount++;
            expectOperand = false;
        }
        else if (current == "(")
        {
            if (!expectOperand)
                throw std::runtime_error("Missing operator");

            ops.push(current);
        }
        else if (current == ")")
        {
            if (expectOperand)
                throw std::runtime_error("Missing number");

            while (!ops.empty() && ops.top() != "(")
            {
                output[outputCount] = ops.top();
                outputCount++;
                ops.pop();
            }

            if (ops.empty())
                throw std::runtime_error("Mismatched parentheses");

            ops.pop();
            expectOperand = false;
        }
        else if (isUnary(current))
        {
            ops.push(current);
        }
        else
        {
            if (expectOperand)
                throw std::runtime_error("Missing number");

            while (!ops.empty() && isOperator(ops.top()))
            {
                std::string top = ops.top();

                bool shouldPop = isRightAssociative(current)
                    ? precedence(top) > precedence(current)
                    : precedence(top) >= precedence(current);

                if (!shouldPop)
                    break;

                output[outputCount] = top;
                outputCount++;
                ops.pop();
            }

            ops.push(current);
            expectOperand = true;
        }
    }

    if (expectOperand)
        throw std::runtime_error("Expression ends with an operator");

    while (!ops.empty())
    {
        if (ops.top() == "(")
            throw std::runtime_error("Mismatched parentheses");

        output[outputCount] = ops.top();
        outputCount++;
        ops.pop();
    }

    return outputCount;
}

Node* ExpressionTree::buildFromPostfix(
    const std::string expression[],
    int count)
{
    std::stack<Node*> st;

    for (int i = 0; i < count; i++)
    {
        std::string current = expression[i];

        if (isNumber(current))
        {
            st.push(new Node(current));
        }
        else if (isUnary(current))
        {
            if (st.empty())
                throw std::runtime_error("Missing operand");

            Node* operand = st.top();
            st.pop();
            st.push(new Node(current, nullptr, operand));
        }
        else if (isOperator(current))
        {
            if (st.size() < 2)
                throw std::runtime_error("Not enough numbers");

            Node* right = st.top();
            st.pop();

            Node* left = st.top();
            st.pop();

            st.push(new Node(current, left, right));
        }
        else
        {
            throw std::runtime_error("Unexpected value");
        }
    }

    if (st.size() != 1)
        throw std::runtime_error("Too many numbers");

    return st.top();
}

void ExpressionTree::buildTree(const std::string& expression)
{
    clear();

    std::string parts[MAX_PARTS];
    std::string marked[MAX_PARTS];
    std::string postfix[MAX_PARTS];

    int count = splitExpression(expression, parts);

    if (isPostfix(parts, count))
    {
        lastWasPostfix = true;
        root = buildFromPostfix(parts, count);
    }
    else
    {
        lastWasPostfix = false;

        int markedCount = markUnary(parts, count, marked);
        int postfixCount = infixToPostfix(marked, markedCount, postfix);

        root = buildFromPostfix(postfix, postfixCount);
    }
}
