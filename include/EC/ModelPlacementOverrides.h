#pragma once
#include <stddef.h>
#include <hash_map>
#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"

namespace EC
{
class ModelPlacementOverrides
{
  public:
    struct ParametersCompare
    {
        enum
        {
            bucket_size = 4,
            min_buckets = 8
        };
        size_t operator()(unsigned int k) const
        {
            return k;
        }
        bool operator()(unsigned int a, unsigned int b) const
        {
            return a < b;
        }
    };
    typedef stdext::hash_map<unsigned int, ECBase::ECString, ParametersCompare> ParametersMap;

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
