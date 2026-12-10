#ifndef CINDER__API_H
#define CINDER__API_H


#include <stdint.h>
#include <stddef.h>

#include <choir/APITypes.h>

#define CINDER_API

#if defined(__cplusplus)
#  define CINDER_HEADER_BEGIN  extern "C" {
#  define CINDER_HEADER_END    }
#else
#  define CINDER_HEADER_BEGIN
#  define CINDER_HEADER_END
#endif


#endif /* CINDER__API_H */
