#pragma once
#include <stddef.h>
#include <hash_map>
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "Math/VectorUA4f.h"

namespace EC
{
class ModelPlacementOverrides
{
  public:
    // keyed by name: its copy allocates 0x34-byte nodes (_Buynode 0x00546900 from
    // 0x005CDC80) and ReadModelPlacement 0x00A299B0 finds the value at node+0x24;
    // the key hashes through Crc32Wide (lower_bound 0x00A28B50)
    typedef stdext::hash_map<ECBase::ECString, Math::VectorUA4f, ECBase::ECHashParams<ECBase::ECString> > ParametersMap;

    ModelPlacementOverrides(Math::VectorUA4f v);                   // 0x0054E770
    ModelPlacementOverrides(const ModelPlacementOverrides &other); // 0x005CED70

    ParametersMap parameters; // +0x00
    ECBase::ECString name;    // +0x28
    struct VectorStorage
    {
        __declspec(align(4)) unsigned char bytes[sizeof(Math::VectorUA4f)];
        VectorStorage()
        {
        }
        explicit VectorStorage(const void *src)
        {
            reinterpret_cast<Math::VectorUA4f *>(bytes)->VectorUA4f::VectorUA4f(src);
        }
    } value; // +0x44
};
typedef char ModelPlacementOverrides_off_parameters[offsetof(ModelPlacementOverrides, parameters) == 0x00 ? 1 : -1];
typedef char ModelPlacementOverrides_off_name[offsetof(ModelPlacementOverrides, name) == 0x28 ? 1 : -1];
typedef char ModelPlacementOverrides_off_value[offsetof(ModelPlacementOverrides, value) == 0x44 ? 1 : -1];
typedef char ModelPlacementOverrides_size[sizeof(ModelPlacementOverrides) == 0x54 ? 1 : -1];
} // namespace EC
