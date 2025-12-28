#pragma once

#include "defines.h"

typedef enum resource_type {
    RESOURCE_TYPE_MEDIA_WIKI,
    RESOURCE_TYPE_UNKNOWN
} resource_type;

typedef struct resource {
    resource_type type;
    char *filename;
    void *internal_data;
} resource;
