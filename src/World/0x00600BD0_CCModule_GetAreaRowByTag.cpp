#include "CCModule.h"

// FUNCTION: 0x00600BD0
Gff4::StructReader CCModule::GetAreaRowByTag(ECBase::ECString tag)
{
    Gff4::StructReader result;
    result.image = 0;
    result.imageSize = 0;
    result.dataPtr = 0;

    if (areaMap.map.find(tag) != areaMap.map.end()) {
        int idx = areaMap.GetOrDefault(tag);
        if (idx != -1) {
            result = areaListReader.GetStructElement((unsigned int)idx);
        }
    } else {
        for (unsigned int i = 0; i < addInAreaMaps.size(); ++i) {
            AreaListEntry& row = addInAreaMaps[i];
            if (row.map.find(tag) != row.map.end()) {
                int idx = addInAreaMaps[i].GetOrDefault(tag);
                Gff4::StructReader found;
                found = unk32C[i].GetStructElement((unsigned int)idx);
                return found;
            }
        }
    }
    return result;
}
