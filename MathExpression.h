// OMAR

#ifndef MATHEXPRESSION_H
#define MATHEXPRESSION_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
    class MathExpression;
}
QT_END_NAMESPACE

class MathExpression : public QMainWindow
{
    Q_OBJECT

public:
    MathExpression(QWidget* parent = nullptr);
    ~MathExpression();

private slots:

    void on_calculateButton_clicked();

    void on_expressionInput_returnPressed();

private:
    Ui::MathExpression* ui;
};

#endif
