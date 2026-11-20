#include <stdio.h>

struct FeslConfig {
    void FUN_00424580(const char* name, unsigned int count);
    void FUN_00424690(const char* name, const char* value);
};

// Writes "<name>.[]" = count, then "<name>.<i>" = values[i] for each element.
// FUNCTION: 0x00425F90
void __stdcall FUN_00425F90(FeslConfig* cfg, const char** values, unsigned int count, const char* name)
{
    int key[16];
    int idx[16];
    sprintf((char*)key, "%s.[]", name);
    cfg->FUN_00424580((char*)key, count);
    for (unsigned int i = 0; i < count; i++) {
        sprintf((char*)idx, "%s.%d", name, i);
        cfg->FUN_00424690((char*)idx, values[i]);
    }
}
