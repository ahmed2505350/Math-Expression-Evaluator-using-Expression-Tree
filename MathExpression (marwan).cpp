#include "MathExpression.h"
#include "ui_MathExpression.h"
#include "ExpressionTree.h"

#include <QMessageBox>
#include <stdexcept>

#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QPainter>
#include <QMap>
#include <QPen>
#include <QBrush>
#include <QFont>

static const double NODE_RADIUS = 20.0;
static const double COLUMN_GAP = 50.0;
static const double LEVEL_GAP = 70.0;

// MARWAN

static void layoutTree(const Node* node, int depth, int& column,
    QMap<const Node*, QPointF>& positions)
{
    if (!node) return;

    layoutTree(node->left, depth + 1, column, positions);
    positions[node] = QPointF(column * COLUMN_GAP, depth * LEVEL_GAP);
    column++;
    layoutTree(node->right, depth + 1, column, positions);
}

static void drawTree(QGraphicsScene* scene, const Node* node,
    const QMap<const Node*, QPointF>& positions)
{
    if (!node) return;

    QPointF p = positions.value(node);
    QPen pen(Qt::black, 2);

    const Node* children[2] = { node->left, node->right };

    for (const Node* child : children)
    {
        if (!child) continue;

        scene->addLine(QLineF(p, positions.value(child)), pen)->setZValue(0);
        drawTree(scene, child, positions);
    }

    scene->addEllipse(p.x() - NODE_RADIUS, p.y() - NODE_RADIUS,
        2 * NODE_RADIUS, 2 * NODE_RADIUS,
        pen, QBrush(Qt::white))->setZValue(1);

    QString text = QString::fromStdString(
        node->value == "~" ? "-" : node->value);

    QGraphicsSimpleTextItem* label =
        scene->addSimpleText(text, QFont("Arial", 12, QFont::Bold));

    QRectF box = label->boundingRect();

    label->setPos(
        p.x() - box.width() / 2,
        p.y() - box.height() / 2);

    label->setZValue(2);
}

static void showTree(QGraphicsScene* scene, const Node* root)
{
    scene->clear();

    QMap<const Node*, QPointF> positions;

    int column = 0;

    layoutTree(root, 0, column, positions);
    drawTree(scene, root, positions);

    scene->setSceneRect(
        scene->itemsBoundingRect().adjusted(-10, -10, 10, 10));
}
