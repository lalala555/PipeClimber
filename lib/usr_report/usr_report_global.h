#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(USR_REPORT_LIB)
#  define USR_REPORT_EXPORT Q_DECL_EXPORT
# else
#  define USR_REPORT_EXPORT Q_DECL_IMPORT
# endif
#else
# define USR_REPORT_EXPORT
#endif
