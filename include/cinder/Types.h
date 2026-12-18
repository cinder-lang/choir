#ifndef CINDER__TYPES_H_
#define CINDER__TYPES_H_


#include <choir/Types.h>
#include <choir/Source.h>

typedef struct CinderModulePath {
    ChoirStrings pieces;
    ChoirLocation location;
} CinderModulePath;

typedef struct CinderModuleFragmentHeader {
    CinderModulePath declared_module;
    CinderModulePath* declared_imports;
    size_t import_count;
} CinderModuleFragmentHeader;


#endif /* CINDER__TYPES_H_ */
