// Observer.h provides the reconstructed one-parameter std::vector used by
// the stage. MessageObserver.h uses the allocator-aware library template.
#include "CResARE.h"  // verified class header (tools/adopt.py)
#define wstring LibraryWString
#define vector LibraryVector
#include "SmartData/IAttribute.h"
#include <vector>
#include "Messages/MessageReceiver.h"
#define MessageReceiver ObserverReceiver
#include "Messages/MessageObserver.h"
#undef MessageReceiver
#undef wstring
#undef vector

#define Observer LegacyObserver
#define Observable ObserverObservable
#include "Messages/Observer.h"
#undef Observable
#undef Observer

#include <intrin.h>
#include <new>
#define vector RimVector
#define wstring RimWString
#define ECDynArray RimDynArray
#define ClassInfo RimClassInfo
#include "RIMTreeManager.h"
#undef ClassInfo
#undef ECDynArray
#undef wstring
#undef vector

#define vector EffectVector
#define Stub EffectStub
#include "SEffectsHolder.h"
#undef Stub
#undef vector
#include "CGameObject.h"

namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}

class CClientExoApp {
public:
    char pad0[0xc0];
    RIMTreeManager* moduleResourceManager;
};
extern CClientExoApp* g_clientExoApp;

namespace SmartData {
class SmartObject : public Messages::MessageObserver {
public:
    virtual ~SmartObject();
};
class NamedMemberLookup;
typedef ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > MemberMap;
// The named-member specialization has a lookup slot before its destructor,
// unlike the scalar object-id attribute in CGameObject.
template<> class Attribute<MemberMap, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
};
typedef Attribute<MemberMap, NamedMemberLookup, InternalStorage, ObserverNotification> MemberAttribute;
class AttrMap2 {
public:
    virtual ~AttrMap2();
};
}

class CCArea : public CGameObject, public CResARE, public SEffectsHolder, public SmartData::SmartObject, public SmartData::MemberAttribute, public SmartData::AttrMap2 {
public:
    virtual ~CCArea();
    virtual void GetDebugString(void*);
    virtual unsigned int Get();
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int);
    virtual void* GetObjectTimer();
    virtual int CreateVisualForEffect(void*);
    virtual int CreateVisual(int, int, int, int, int);
    void DestroyContents();
    char pad0[0x6e8 - 0xf8];
};

class SharedCharacterStage : public CCArea {
public:
    virtual ~SharedCharacterStage();
    int pad1;
    std::vector<unsigned int> objects;
};

// FUNCTION: 0x007070F0
SharedCharacterStage::~SharedCharacterStage()
{
    ECBase::ECDynArray<unsigned int>* arr = (ECBase::ECDynArray<unsigned int>*)&objects;
    arr->Clear(false);
    DestroyContents();
    RIMTreeManager* mrm = g_clientExoApp->moduleResourceManager;
    if (mrm->rootTree != 0) {
        Stub* s = (Stub*)((char*)this + 0x480);
        void* key = s->GetAddress_0xC();
        RIMTree* node = mrm->FindNode(key);
        if (node != 0) {
            RIMTree* tree = node->parent;
            mrm->Unload(tree);
            mrm->Update(0.0f);
        }
    }
}
