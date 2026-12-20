#include "MathExpression.h"
#include <QtWidgets/QApplication>

// MARWAN
int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    MathExpression window;
    window.show();
    return app.exec();
}
