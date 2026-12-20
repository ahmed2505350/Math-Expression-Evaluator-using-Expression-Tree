#include "MathExpression.h"
#include "ui_MathExpression.h"
#include "ExpressionTree.h"

#include <QMessageBox>
#include <stdexcept>

// gui libraries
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
// OMAR


MathExpression::MathExpression(QWidget* parent)
    : QMainWindow(parent),
    ui(new Ui::MathExpression)
{
    ui->setupUi(this);

    ui->treeView->setScene(new QGraphicsScene(this));
    ui->treeView->setBackgroundBrush(Qt::white);
    ui->treeView->setRenderHint(QPainter::Antialiasing);
}

MathExpression::~MathExpression()
{
    delete ui;
}

// Enter to calculate
void MathExpression::on_expressionInput_returnPressed()
{
    on_calculateButton_clicked();
}

// Calculate button
void MathExpression::on_calculateButton_clicked()
{
    ui->answerLabel->setText("-");
    ui->treeView->scene()->clear();

    QString expression = ui->expressionInput->text().trimmed();

    if (expression.isEmpty())
    {
        QMessageBox::warning(this, "Error",
            "Please enter an expression.");
        return;
    }

    try
    {
        ExpressionTree tree;

        tree.buildTree(expression.toStdString());

        int result = tree.evaluate();

        ui->answerLabel->setText(QString::number(result));

        showTree(ui->treeView->scene(), tree.getRoot());
    }
    catch (const std::exception& e)
    {
        QMessageBox::critical(this, "Error",
            QString("Invalid expression: %1").arg(e.what()));
    }
}
