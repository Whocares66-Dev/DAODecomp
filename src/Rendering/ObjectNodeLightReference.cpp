// The original translation unit of the object 0x00463280..0x004632F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/ObjectNodeLightReference.h"
#include "ECBase/ECDynArray.h"
#include "General/SafePointer.h"

// From
// src/Rendering/0x00463280_Renderer_ObjectNodeLightReference_ObjectNodeLightReference.cpp

#include "Renderer/LightList.h"
#include "Renderer/LightGroup.h"
#include "Renderer/LightSlot.h"
#include "Renderer/Renderer.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeLight.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "ECBase/ECStaticArray.h"

typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightPointer;

template <> void std::vector<LightPointer>::push_back(const LightPointer &);

namespace Renderer
{
template <class T> static __forceinline T &AtOrEmpty(std::vector<T> &v, unsigned index)
{
    if (index < v.size())
    {
        return v[index];
    }
    return VectorAtOrEmpty<T>::s_default;
}

typedef General::SafePointer<ObjectNodeLightReference> LightRef;

inline bool LightList::LightBefore::operator()(LightRef &left, LightRef &right) const
{
    return LightList::LightBefore(reinterpret_cast<GraphicsStructures::ObjectNodeLight *>(left.Get()->unk18),
                                  reinterpret_cast<GraphicsStructures::ObjectNodeLight *>(right.Get()->unk18));
}

} // namespace Renderer

static inline bool ContainsLightId(const ECBase::ECStaticArray<int> &subset, int id)
{
    unsigned total = subset.count;
    const int *ids = subset.data;
    for (unsigned i = 0; i < total; ++i)
    {
        int candidate = ids[i];
        if (candidate == id)
            return true;
        if (candidate > id)
            return false;
    }
    return false;
}

namespace Renderer
{
// FUNCTION: 0x00463280
ObjectNodeLightReference::ObjectNodeLightReference(int p)
{
    unk18 = p;
}

// FUNCTION: 0x004632B0
ObjectNodeLightReference::~ObjectNodeLightReference()
{
    unk18 = 0;
}

} // namespace Renderer

// FUNCTION: 0x004632D0
Renderer::LightList::~LightList()
{
    score = 0;
    count = 0;
}
