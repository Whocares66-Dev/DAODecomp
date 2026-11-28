#include "ECBase/ECDynArray.h"
#include <string>
#include <string.h>

namespace Graphics
{

struct ShaderParameterRecord
{
    std::string name;
    unsigned int unk1C;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
};

static bool FindParameterRecord(const ECBase::ECDynArray<ShaderParameterRecord> &records, const char *name,
                                const ShaderParameterRecord **out)
{
    unsigned int count = (unsigned int)records.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        const ShaderParameterRecord &rec = records[i];
        if (_stricmp(name, rec.name.c_str()) == 0)
        {
            *out = &rec;
            return true;
        }
    }
    return false;
}

// From src/Rendering/0x00504660_Graphics_MaterialPass_FindParameterRecord.cpp
// FUNCTION: 0x00504660 FindParameterRecord
bool CallFindParameterRecord(const ECBase::ECDynArray<ShaderParameterRecord> &records, const char *name,
                             const ShaderParameterRecord **out)
{
    return FindParameterRecord(records, name, out);
}

} // namespace Graphics
