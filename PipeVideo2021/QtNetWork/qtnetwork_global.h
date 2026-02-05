#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(QTNETWORK_LIB)
#  define QTNETWORK_EXPORT Q_DECL_EXPORT
# else
#  define QTNETWORK_EXPORT Q_DECL_IMPORT
# endif
#else
# define QTNETWORK_EXPORT
#endif
