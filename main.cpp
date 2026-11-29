#include <QApplication>

#include <QPluginLoader>
#include <QDebug>

#include "core/interfaces/ShapePlugin.h"
#include "windows/MainWindow/mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    QPluginLoader loader(
    QCoreApplication::applicationDirPath()
    + "/editor_plugins/CirclePlugin.dll"
);

    QObject* instance = loader.instance();

    if (!instance) {
        qDebug() << loader.errorString();
    } else {
        auto* plugin = qobject_cast<ShapePlugin*>(instance);

        if (plugin) {
            qDebug() << QString::fromStdString(
                plugin->getShapeName()
            );

            Point center(100, 100);

            Shape* shape = plugin->createShape(
                plugin->getDefaultSizes(),
                center
            );

            if (shape) {
                qDebug() << "Shape created successfully";
                delete shape;
            }
        }
    }

    MainWindow mainWin;

    mainWin.show();

    return QApplication::exec();
}
