#include "GraphicsStructures/MaterialObjectInstancePropertiesBuilder.h"

#include "Graphics/MaterialObject.h"

extern "C" int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

namespace GraphicsStructures
{
struct AttrMap
{
    typedef stdext::hash_map<std::wstring, std::wstring> Entries;
    Entries entries;
    std::wstring unk28;
    std::wstring unk44;
};
} // namespace GraphicsStructures

using GraphicsStructures::AttrMap;

struct AttrIterator
{
    AttrMap::Entries::const_iterator it;
    bool more;
};

typedef std::list<AttrMap::Entries::value_type> AttrList;

template <class Node> static __forceinline AttrList::const_iterator First(Node *head, const AttrList *list)
{
    // This is the embedded list of the attribute map already read by the caller.
    __assume(list != 0);
    Node *first = *(Node **)head;
    return AttrList::const_iterator(first, list);
}

static __forceinline void *MakeMaterial(void *p)
{
    void *materialObject;
    if (p == 0)
        materialObject = 0;
    else
        materialObject = new Graphics::MaterialObject(p);
    return materialObject;
}
// From
// src/Rendering/0x00587C30_GraphicsStructures_MaterialObjectInstancePropertiesBuilder_MaterialObjectInstanc.cpp
// FUNCTION: 0x00587C30
GraphicsStructures::MaterialObjectInstancePropertiesBuilder::MaterialObjectInstancePropertiesBuilder(
    void *makeMaterialObject)
    : builder((void *)0, (void *)(materialObject = (int)MakeMaterial(makeMaterialObject)))
{
}

// From
// src/Rendering/0x00587CD0_GraphicsStructures_MaterialObjectInstancePropertiesBuilder_ReadAttributes.cpp
// FUNCTION: 0x00587CD0
void GraphicsStructures::MaterialObjectInstancePropertiesBuilder::ReadAttributes(void *attributeMap)
{
    StartChildElement(L"MaterialObject", attributeMap);
}

// From
// src/Rendering/0x00587CF0_GraphicsStructures_MaterialObjectInstancePropertiesBuilder_EndElement.cpp
// FUNCTION: 0x00587CF0
void GraphicsStructures::MaterialObjectInstancePropertiesBuilder::EndElement(const wchar_t *name)
{
    if (materialObject != 0)
    {
        if (_wcsicmp(name, L"MaterialObjectParameters") == 0)
        {
            builder.EndElement((unsigned short *)L"MaterialObject");
            return;
        }
        builder.EndElement((unsigned short *)name);
    }
}

// From
// src/Rendering/0x00587E30_GraphicsStructures_MaterialObjectInstancePropertiesBuilder_MaterialObjectInstanc.cpp
// FUNCTION: 0x00587E30
GraphicsStructures::MaterialObjectInstancePropertiesBuilder::~MaterialObjectInstancePropertiesBuilder()
{
}

// FUNCTION: 0x005B4D80
bool GraphicsStructures::MaterialObjectInstancePropertiesBuilder::EndChildElement(const wchar_t *, void *,
                                                                                  bool *handled)
{
    *handled = false;
    return true;
}
