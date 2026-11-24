#define DAO_ADOPT_AREA_LOAD_TYPES
#define DAO_EXTERNAL_WSTRING_OPERATIONS
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// Keep the standard-allocator string lifetime operations out of line, as in the exe.
extern template __declspec(noinline) std::basic_string<wchar_t>::basic_string();
extern template __declspec(noinline) std::basic_string<wchar_t>::basic_string(const ECBase::ECString&);
extern template __declspec(noinline) ECBase::ECString::~basic_string();
#define LOCSTRING_COPY_CTOR
#define LOCSTRING_ASSIGN
#include <LocString.h>
#include <CGameObject.h>
#include <CRules.h>

extern char g_emptyString;
class CResGFF {
public:
    unsigned char ReadFieldBYTE(unsigned int*, char*, int*, unsigned char);
    int ReadFieldINT(unsigned int*, char*, int*, int);
    LocString ReadFieldCExoLocString(unsigned int*, char*, int*, const LocString&);
};
namespace Gff4 {
class BlockRef {
public:
    int unk0;
    unsigned char GetUInt8(unsigned int, const unsigned char&);
    unsigned int GetRawDword(unsigned int, const unsigned int&);
    bool HasField(unsigned int);
    bool IsFieldUnset(unsigned int);
    LocString GetTlkString(unsigned int, const LocString&);
    ECBase::ECString GetStringById(unsigned int, void*);
};
}
class CCModule { public: int SetNamedSlot(ECBase::ECString*, int); };
class CClientExoApp { public: CCModule* GetModule(); };
extern CRules* g_rules;
extern CClientExoApp* g_clientExoApp;
class IconAttr {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void NotifyObservers();
    void* GetAddress_0xC();
};
class CCObject : public CGameObject {
public:
    int ReadFields(CResGFF*, unsigned int*, unsigned int);
    void LoadFromStruct(Gff4::BlockRef*);
    int pad18[(0xb8-0x18)/4];
    ECBase::ECString tagText;
    int padD4[(0x440-0xd4)/4];
};
class CCWayPoint : public CCObject {
public:
    int hasMapNote;
    int mapNoteEnabled;
    int mapNoteType;
    int pad44c[0xd];
    IconAttr icon;
    void SetMapNoteText(ECBase::ECString);
    void SetMapNoteLocString(LocString);
    void UpdateMapNoteList();
    int Load(CResGFF*, unsigned int*, Gff4::BlockRef*);
};
// FUNCTION: 0x007C4520
int CCWayPoint::Load(CResGFF* gff3, unsigned int* structId, Gff4::BlockRef* saveStruct)
{
    if (gff3) {
        int ok;
        int hasNote;
        CCObject::ReadFields(gff3, structId, 2);
        hasNote = gff3->ReadFieldBYTE(structId, "HasMapNote", &ok, 0);
        if (ok != 0 && hasNote != 0) {
            int enabled = gff3->ReadFieldBYTE(structId, "MapNoteEnabled", &ok, 0);
            int noteType = gff3->ReadFieldINT(structId, "MapNoteType", &ok, 0);
            LocString ls;
            ls = gff3->ReadFieldCExoLocString(structId, "MapNote", &ok, ls);
            if (ok != 0) {
                hasMapNote = hasNote;
                mapNoteEnabled = enabled;
                mapNoteType = noteType;
                SetMapNoteLocString(ls);
                int mt = mapNoteType;
                if (mt != 0) {
                    void* address = icon.GetAddress_0xC();
                    g_rules->GetString(0x6a, mt, 0xbcddb871, address);
                    icon.NotifyObservers();
                }
            }
        }
    } else {
        Gff4::BlockRef* r = saveStruct;
        if (saveStruct->unk0 != 0) {
            CCObject::LoadFromStruct(saveStruct);
            hasMapNote = r->GetUInt8(0x4146, 0);
            if (hasMapNote != 0) {
                mapNoteEnabled = r->GetUInt8(0x4147, 0);
                unsigned int t = r->GetRawDword(0x4149, 0);
                mapNoteType = t;
                if (t != 0) {
                    void* address = icon.GetAddress_0xC();
                    g_rules->GetString(0x6a, t, 0xbcddb871, address);
                    icon.NotifyObservers();
                }
                if (r->HasField(0x414a) && !r->IsFieldUnset(0x414a)) {
                    LocString ls;
                    ls = r->GetTlkString(0x414a, ls);
                    SetMapNoteLocString(ls);
                } else {
                    ECBase::ECString s = r->GetStringById(0x4148, &g_emptyString);
                    SetMapNoteText(s);
                }
            }
        }
    }
    typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IdAttr;
    IdAttr* at = &CGameObject_data;
    unsigned int id = at->Get();
    ECBase::ECString* tag = &tagText;
    g_clientExoApp->GetModule()->SetNamedSlot(tag, id);
    UpdateMapNoteList();
    ECBase::ECString str;
    const wchar_t* p = tag->c_str();
    ECBase::ECString::Format(&str, (unsigned short*)L"(%u)%ls", at->Get(), p);
    // Slot 0x70 accepts a text argument (the shared base header omits it).
    struct VTable { void* slots[28]; void (__thiscall* vf70)(CGameObject*, const wchar_t*); };
    (*(VTable**)this)->vf70(this, str.c_str());
    vf64();
    return true;
}
