#ifndef PLUGINMANAGER_H
#define PLUGINMANAGER_H

#include <QPluginLoader>
#include <memory>
#include <vector>

#include "core/interfaces/ShapePlugin.h"

class PluginManager {
private:
    std::vector<std::unique_ptr<QPluginLoader>> loaders;
    std::vector<ShapePlugin*> shapePlugins;

public:
    void loadPlugins(const QString& path);

    const std::vector<ShapePlugin*>& getShapePlugins() const;
};

#endif