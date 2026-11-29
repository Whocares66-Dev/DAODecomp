#include "SmartData/TokenManager.h"
#include "SmartData/Attribute.h"

typedef ECBase::ECHashMap<unsigned int, SmartData::IAttribute *> TokenRoots;
typedef SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup> ObjectAttribute;
typedef SmartData::Attribute<TokenRoots, SmartData::NamedMemberLookup> RootAttribute;

inline __declspec(noinline) TokenRoots *RootAttribute::GetValueAddress()
{
    return &value;
}

// FUNCTION: 0x005C6550
unsigned int SmartData::TokenManager::FindKeyOfObject(void *object)
{
    TokenRoots *roots = tokens.GetValueAddress();
    TokenRoots::Cursor pos = roots->First();
    while (pos.second)
    {
        if (static_cast<ObjectAttribute *>(roots->GetValue(pos))->Get() == object)
            return roots->GetKey(pos);
        tokens.GetValueAddress()->Next(pos);
    }
    return 0xffffffffu;
}
