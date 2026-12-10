#ifndef CHOIR__API_H
#define CHOIR__API_H


#include <stddef.h>

#include "APITypes.h"

#define CHOIR_API

#if defined(__cplusplus)
#  define CHOIR_HEADER_BEGIN  extern "C" {
#  define CHOIR_HEADER_END    }
#else
#  define CHOIR_HEADER_BEGIN
#  define CHOIR_HEADER_END
#endif

#define CHOIR_FALSE  (0)
#define CHOIR_TRUE   (!CHOIR_FALSE)


#endif /* CHOIR__API_H */
