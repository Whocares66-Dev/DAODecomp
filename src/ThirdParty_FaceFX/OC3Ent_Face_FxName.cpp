#include "Math/Vector4f.h"

// From src/ThirdParty_FaceFX/0x00A08BE0_OC3Ent_Face_FxName_GetAsString.cpp
namespace OC3Ent
{
namespace Face
{
    class FxName
    {
    public:
        const char* GetAsString();
        static int NullName;
        int unk0;
        int unk4;
    };
}
}

// FUNCTION: 0x00A08BE0
const char* OC3Ent::Face::FxName::GetAsString()
{
    if (unk0 == 0)
        unk0 = NullName;
    return *(const char**)unk0 + 8;
}

// From src/ThirdParty_FaceFX/0x00A098E0_OC3Ent_Face_FxName_FxName.cpp
// Candidate for 0x00573200 OC3Ent::Face::FxName::FxName. Check: python tools/daocheck.py <this file>

namespace GraphicsStructures
{
template <class T> class Array
{
public:
    int unk0;
    void* operator=(void* src);
};
}

namespace ECBase
{
template <class T> class ECDynArray : public GraphicsStructures::Array<T>
{
public:
    ECDynArray(const ECDynArray& source);
};
}

// FUNCTION: 0x00A098E0
template <> ECBase::ECDynArray<Math::Vector4f>::ECDynArray(const ECBase::ECDynArray<Math::Vector4f>& source)
{
    this->unk0 = 0;
    GraphicsStructures::Array<Math::Vector4f>::operator=(const_cast<ECDynArray*>(&source));
}
