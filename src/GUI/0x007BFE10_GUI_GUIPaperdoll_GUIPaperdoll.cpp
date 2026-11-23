#define DAO_TOKEN_WSTRING_OPERATIONS
#define DAO_WSTRING_UNION_BUFFER
#define DAO_GUI_WSTRING_OPERATIONS
#define DAO_CONTENT_WSTRING_OPERATIONS
#define DAO_EXTERNAL_WSTRING_OPERATIONS
#include <stddef.h>
#include "EquipmentChangedMessage.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "SmartData/TokenStringNotifier.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)

#undef GetClassInfo
#undef RegisterClass

// Explicit construction keeps the temporary's address independent of the
// constructor return value, as in the original. Word storage avoids a GS array.
class EquipmentPath {
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
public:
    __forceinline EquipmentPath(const wchar_t* path) { get().ECString::ECString(path); }
    __forceinline ~EquipmentPath() { get().~ECString(); }
    __forceinline ECBase::ECString& get() { return *reinterpret_cast<ECBase::ECString*>(storage); }
};

class CCCreature;

namespace std {
template<class T> class vector<T*, allocator<T*> > {
public:
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { ((vector<void*>*)this)->_Tidy(); }
    int pad[4];
};
template<> class vector<unsigned int, allocator<unsigned int> > {
public:
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { ((vector<void*>*)this)->_Tidy(); }
    int pad[4];
};
template<class T> class _Tree { public:
    int unk0; void** head; int size, unkC, unk10;
    void** _Buynode();
    _Tree() { head = _Buynode(); *((unsigned char*)head+0x15)=1; head[1]=head; head[0]=head; head[2]=head; size=0; unk10=0; }
    ~_Tree();
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n) : std::vector<T>(n) {}
    ~ECDynArray() {}
};
}

namespace SmartData {
class PointerMemberLookup {};
class IndexedPointerMemberLookup {};
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(const T& value);
    ~Attribute() throw();
    int pad[4];
};
template<class T,class L,class S,class N> class Attribute<ECBase::ECDynArray<T>,L,S,N> {
public: Attribute(const std::vector<T>& value); ~Attribute(); int pad[7];
};
template<> class Attribute<bool,NoMemberLookup,InternalStorage,ObserverNotification> {
public: Attribute(const bool& value) throw(); ~Attribute(); int pad[4];
};
class NamedMemberLookup;
}
namespace ECBase { template<class T> class ECHashParams; template<class K,class V,class P> class ECHashMap; }
namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: virtual void* FindMember(unsigned int); virtual ~Attribute();
 virtual void AddMember(unsigned, void*); virtual void RemoveMember(unsigned);
 virtual unsigned char SetMemberName(void*,unsigned); virtual void* GetMemberName(unsigned);
 virtual void vf20(); virtual void SetFromText(void*); virtual void* GetTextInto(void*);
 virtual void* GetText(void*); virtual double GetNumber();
 virtual void* CreateMemberIterator();
 int pad[12];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
public: SmartObject(); virtual ~SmartObject();
};
}

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(void* object);
    ~SynchSafePointer();
    int pad[2];
};
}

#include <Quaternion.h>
#include <stdlib.h>
#include <string.h>

class MorphModel;
class PaperdollData;
class IPaperdollLister;
class Anim30c;
namespace Graphics { class IBaseObject; class ISceneInstance; }
namespace GraphicsStructures { class SceneCamera; }
namespace Renderer { class Renderer; }

namespace GUI {
class HeadPreset { public: struct ModelWeight; };
}
namespace std {
template<> class vector<GUI::HeadPreset::ModelWeight, allocator<GUI::HeadPreset::ModelWeight> > {
public: vector(unsigned); ~vector() { ((vector<void*>*)this)->_Tidy(); } int pad[4];
};
template<> class vector<pair<wstring,int>, allocator<pair<wstring,int> > > {
public: vector(unsigned); ~vector() { ((vector<void*>*)this)->_Tidy(); } int pad[4];
};
}
namespace GUI {
class GUIPaperdoll : public SmartData::SmartObject {
public:
    class CharData; class Command; class CommandCreateMorph;
    GUIPaperdoll(int arg1, int arg2);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIPaperdoll();
    static float s_initialCameraPitch;
    void ResetMorphEditor();
    int unk58;
    SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrCC;
    unsigned char flag6C;
    Graphics::IBaseObject* obj70;
    Graphics::IBaseObject* obj74;
    Multithreading::SynchSafePointer<int> sync78;
    Renderer::Renderer* p80;
    Graphics::ISceneInstance* p84;
    GraphicsStructures::SceneCamera* unk88;
    SmartData::TokenStringNotifier tsn8C;
    unsigned char flagD8, flagD9;
    std::_Tree<int> tree;
    std::vector<unsigned int> vecF0;
    SmartData::Attribute<ECBase::ECDynArray<CharData*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr100;
    float field11C;                // 0x11c
    Quaternion field120;           // 0x120
    Vector3 field130; float f13C;
    int unk140;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr144;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr154;
    float f164, f168, f16C;
    Vector3 field170; float f17C;
    Vector3 field180; float f18C;
    Vector3 field190; float f19C;
    Quaternion field1A0;
    Quaternion field1B0;
    int unk1C0;
    int unk1C4;
    float f1C8;
    float field1CC;
    MorphModel* field1D0;
    std::vector<std::wstring> vec1D4;
    PaperdollData* field1E4;
    std::vector<HeadPreset::ModelWeight> vec1E8;
    int pad1F8[0x32];              // 0x1f8..0x2c0
    std::vector<std::pair<std::wstring,int> > vec2C0;
    IPaperdollLister* lister2d0;               // 0x2d0
    int arg2d4;                    // 0x2d4
    int arg2d8;                    // 0x2d8
    std::vector<Command*> vec2DC;
    CommandCreateMorph* lastMorph;
    int unk2F0, unk2F4, unk2F8;
    std::vector<std::wstring> vec2FC;
    Anim30c* p30c;                    // 0x30c
    Multithreading::SynchSafePointer<int> sync310;
    int unk318;                    // 0x318
};
}

// FUNCTION: 0x007BFE10
GUI::GUIPaperdoll::GUIPaperdoll(int arg1, int arg2)
    : unk58(0),
      attrCC((CCCreature*)0),
      flag6C(0), obj70(0), obj74(0),
      sync78(0),
      p80(0), p84(0), unk88(0),
      tsn8C((void*)&EquipmentPath(L"GUI.SelectedChar.Equipment").get(), new EquipmentChangedMessage(), this),
      flagD9(1),
      vecF0(0),
      attr100(std::vector<CharData*>(0)),
      field11C(25.0f),
      field120(Quaternion::FromYawPitchRoll(30.0f, 0.0f, 0.0f)),
      field130(0.0f,0.0f,0.0f),
      unk140(0),
      attr144((int)0),
      attr154(false),
      f164(GUI::GUIPaperdoll::s_initialCameraPitch),
      field170(0.0f,0.0f,0.0f),
      field180(0.0f,0.0f,0.0f),
      field190(0.0f,0.0f,0.0f),
      field1A0(0.0f,0.0f,0.0f,1.0f),
      field1B0(0.0f,0.0f,0.0f,1.0f),
      unk1C0(0),
      unk1C4(1),
      f1C8(0.0f),
      field1CC((float)((unsigned int)rand() % 40u) + 10.0),
      field1D0(0),
      vec1D4(0),
      field1E4(0),
      vec1E8(0),
      vec2C0(0),
      lister2d0(0),
      arg2d4(arg1),
      arg2d8(arg2),
      vec2DC(0),
      lastMorph(0), unk2F0(0), unk2F4(0), unk2F8(0),
      vec2FC(0),
      p30c(0),
      sync310(0),
      unk318(0)
{
    memset(pad1F8, 0, 200);
    ResetMorphEditor();
}
