#include "CCObject.h"
#include "SmartData/Attribute.h"
#include "CGameObject.h"
#include "SEffectsHolder.h"
// The two effect headers currently carry overlapping helper declarations.
// Keep the standalone holder interface in its own scope until they are unified.
#include "Gff4/TypeWord.h"
namespace StandaloneEffects {
namespace Gff4 { using ::Gff4::TypeWord; }
#include "EffectsHolder.h"
}
namespace Math { struct Vector4f; }

class CCArea;
class CCCreature;
class SubActionProgress;
struct Vec4f;
typedef unsigned int ObjectId;

namespace SmartData {
}

namespace ECBase {
}

// Core's vector algorithms use ECX for the vector and the stack for the key reference.
template<class T> struct StackReference {
    const T& value;
};

template<class T> __forceinline StackReference<T> StackRef(const T& value)
{
    StackReference<T> ref = {value};
    return ref;
}

namespace Core {
template<class T> bool __fastcall VectorContains(const ECBase::ECDynArray<T>& values, StackReference<T> key);
template<class T> void __fastcall VectorRemoveValue(ECBase::ECDynArray<T>& values, StackReference<T> key);
}


class CCCreature : public CCObject {
public:
    virtual void SetTag(void* tag);
    virtual void vf1C4();
    virtual void vf1C8();
    virtual void ReleaseAnimationState();
    virtual int IsDead();

    char pad440[0xba8 - 0x440];
    ECBase::ECDynArray<ObjectId> triggerSet;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(ObjectId id);
};
extern CClientExoApp* g_clientExoApp;

class CCAreaOfEffectObject : public CCObject {
public:
    void ExitListedCreatures(int unused);
    void ScanCreatures(const Math::Vector4f* from, const Math::Vector4f* to);
    void ReattachToOwner(CCArea* area, const Math::Vector4f* position);
};

// FUNCTION: 0x007E5D80
void CCAreaOfEffectObject::ReattachToOwner(CCArea* area, const Math::Vector4f* position)
{
    CClientExoApp* app = g_clientExoApp;
    ObjectId ownerId = attachedToId;
    CCCreature* owner = app->GetCreatureById(ownerId);
    if (!owner || GetArea() != area)
        return;

    if (Core::VectorContains(owner->triggerSet, StackRef((ObjectId)CGameObject_data.Get())) ||
        !(unsigned char)owner->IsActive() || owner->IsDead()) {
        Core::VectorRemoveValue(owner->triggerSet, StackRef((ObjectId)CGameObject_data.Get()));
    }

    ExitListedCreatures(0);
    SetPosition(position, false);
    owner->triggerSet.FindOrAppend((ObjectId)CGameObject_data.Get());
    ScanCreatures(0, 0);
}
