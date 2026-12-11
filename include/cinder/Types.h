#ifndef CINDER__TYPES_H_
#define CINDER__TYPES_H_


#include <choir/Types.h>

typedef struct CinderModulePath {
    const ChoirString* pieces;
    size_t count;
} CinderModulePath;

typedef struct CinderModuleFragmentHeader {
    CinderModulePath declared_module;
    CinderModulePath* declared_imports;
    size_t import_count;
} CinderModuleFragmentHeader;


#endif /* CINDER__TYPES_H_ */
