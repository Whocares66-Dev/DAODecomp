#include "Math/Vector4f.h"
#include "Math/Float4.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Vec4Vector.h"  // verified class header (tools/adopt.py)

// The exe calls this instantiation's push_back as a function of its own.
template<> void std::vector<Math::Float4>::push_back(const Math::Float4& value);

namespace Graphics {
    class MaterialObjectInstance {
    public:
        void SetVector4ArrayParameter(ECBase::ECString* name, ECBase::ECDynArray<Math::Float4>* value, bool byReference);
    };
}

class ObjectWithMaterial {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual Graphics::MaterialObjectInstance* GetMaterialInstance();
};

class AnimBase {
public:
    bool SetTintMaskColors(void* node, void* tintBlock);
};

// The parameter name is the caller's temporary, converted from the literal at the call (no /GS buffer cookie).
static __forceinline void SetVector4Array(ObjectWithMaterial* node, const ECBase::ECString& name,
                                          ECBase::ECDynArray<Math::Float4>* values)
{
    node->GetMaterialInstance()->SetVector4ArrayParameter((ECBase::ECString*)&name, values, false);
}

// FUNCTION: 0x00A604A0
bool AnimBase::SetTintMaskColors(void* node, void* tintBlock)
{
    if (node != 0) {
        ECBase::ECDynArray<Math::Float4> values(0);
        reinterpret_cast<Vec4Vector*>(&values)->Reserve(10);
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x1c));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x2c));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x4c));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x8c));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x5c));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x9c));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x6c));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0xac));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x3c));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x7c));
        SetVector4Array((ObjectWithMaterial*)node, L"mml_vTintMaskColours", &values);
    }
    return true;
}
