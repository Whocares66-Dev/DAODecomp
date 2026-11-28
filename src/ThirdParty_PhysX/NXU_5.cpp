#include <string.h>

namespace NXU
{
char *EnumToString(int value);
}

namespace NXU
{
bool StringToEnum(char *name, int *value);
}

namespace NXU
{
struct Array
{
    unsigned char *first;
    unsigned char *last;
};
class SchemaBlock
{
  public:
    char pad0[0x28];
    int unk28;
    void add(int, const char *, ...);
    void store(const Array &values, const char *name, bool attribute);
};
} // namespace NXU

namespace NXU
{
class CustomCopy
{
  public:
    static unsigned short __stdcall getRemapMaterialIndex(unsigned short index);
};
} // namespace NXU

namespace ECMemory
{
void __cdecl Free(void *p);
}
extern int *DAT_00C3E000;
extern int DAT_00C3E004;
extern int DAT_00C3E008;

namespace NXU
{

// From src/ThirdParty_PhysX/0x0089D5D0_NXU_EnumToString.cpp
// FUNCTION: 0x0089D5D0 NXU::EnumToString
char *EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 0:
        result = "NX_X";
        break;
    case 1:
        return "NX_Y";
    case 2:
        return "NX_Z";
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089D600_NXU_StringToEnum.cpp
// FUNCTION: 0x0089D600
bool StringToEnum(char *name, int *value)
{
    bool result = false;
    if (name)
    {
        if (!_stricmp(name, "NX_X"))
        {
            *value = 0;
            result = true;
        }
        else if (!_stricmp(name, "NX_Y"))
        {
            *value = 1;
            result = true;
        }
        else if (!_stricmp(name, "NX_Z"))
        {
            *value = 2;
            result = true;
        }
    }
    return result;
}

// From src/ThirdParty_PhysX/0x008BA640_NXU_SchemaBlock_store.cpp
// FUNCTION: 0x008BA640
void NXU::SchemaBlock::store(const Array &values, const char *name, bool attribute)
{
    int count = unk28 + 1;
    for (int i = 0; i < count; ++i)
        add(0, "  ");
    add(0, "<%s>", name);
    unsigned int lines = 0;
    bool newline = false;
    for (unsigned int i = 0; i < (unsigned int)(values.last - values.first); ++i)
    {
        add(0, "%02X", values.first[i]);
        if (((i + 1) & 63) == 0)
        {
            add(0, "\r\n");
            int n = unk28 + 2;
            for (int j = 0; j < n; ++j)
                add(0, "  ");
            ++lines;
            newline = true;
        }
        else
            newline = false;
    }
    if (!newline && lines)
    {
        add(0, "\r\n");
        int n = unk28 + 1;
        for (int j = 0; j < n; ++j)
            add(0, "  ");
    }
    add(0, "</%s>\r\n", name);
}

// From src/ThirdParty_PhysX/0x008BC140_NXU_CustomCopy_getRemapMaterialIndex.cpp
// FUNCTION: 0x008BC140
unsigned short __stdcall NXU::CustomCopy::getRemapMaterialIndex(unsigned short index)
{
    return index;
}

// From src/ThirdParty_PhysX/0x008BEBA0_NXU_releaseGlobalInstances.cpp
// FUNCTION: 0x008BEBA0
void releaseGlobalInstances()
{
    int *p = DAT_00C3E000;
    while (p != 0)
    {
        int *next = (int *)*p;
        ECMemory::Free(p);
        p = next;
    }
    DAT_00C3E000 = 0;
    DAT_00C3E004 = 0;
    DAT_00C3E008 = 0;
}
} // namespace NXU
