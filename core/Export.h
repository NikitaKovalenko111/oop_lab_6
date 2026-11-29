#ifndef EDITOR_CORE_EXPORT_H
#define EDITOR_CORE_EXPORT_H

#include <QtCore/qglobal.h>

#ifdef EDITOR_CORE_BUILD
#define CORE_EXPORT Q_DECL_EXPORT
#else
#define CORE_EXPORT Q_DECL_IMPORT
#endif

#endif
