#include "defines.h"

#include "resources/resource_types.h"

typedef struct resource_loader {
    resource_type type;
    resource (*load_func)(char *filename);
    void (*unload_func)();
} resource_loader;

b8 resource_system_initialise();

void resource_system_shutdown();

b8 resource_system_register_loader();
