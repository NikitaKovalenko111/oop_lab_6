#include "PluginManager.h"

#include <QDir>
#include <QLibrary>
#include <QDebug>

void PluginManager::loadPlugins(const QString& path) {
    QDir directory(path);

    for (const auto& file : directory.entryInfoList(QDir::Files)) {
        if (!QLibrary::isLibrary(file.fileName()))
            continue;

        auto loader = std::make_unique<QPluginLoader>(
            file.absoluteFilePath()
        );

        QObject* instance = loader->instance();

        if (!instance) {
            qDebug() << loader->errorString();
            continue;
        }

        auto* plugin = qobject_cast<ShapePlugin*>(instance);

        if (plugin) {
            shapePlugins.push_back(plugin);
            loaders.push_back(std::move(loader));

            qDebug() << "Loaded:" << file.fileName();
        }
    }
}

const std::vector<ShapePlugin*>&
PluginManager::getShapePlugins() const {
    return shapePlugins;
}