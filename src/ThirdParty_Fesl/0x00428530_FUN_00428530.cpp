#include <stdio.h>

struct FeslObject {
    void SetValue(const char*, const char*);
    void SetCount(const char*, unsigned);
};
extern const char DAT_00AE3BB0[];
extern const char DAT_00AE3BB8[];

// FUNCTION: 0x00428530
// Writes indexed keys and their count to the Fesl object.
void __stdcall FUN_00428530(FeslObject* object, const char** values, unsigned count)
{
    int keyStorage[8];
    char* key = (char*)keyStorage;
    unsigned i = 0;
    if (count > 0) {
        do {
            sprintf(key, DAT_00AE3BB0, i);
            object->SetValue(key, values[i]);
            ++i;
        } while (i < count);
    }
    object->SetCount(DAT_00AE3BB8, count);
}
