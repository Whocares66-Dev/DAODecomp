#include "Quaternion.h"
#include "ResRef.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>

// The game's external string entry points retain their call boundaries.
// Storage follows the verified ECString layout.
class AreaText {
    void FUN_004C0D90();
    void FUN_004C2480(const wchar_t*);
    void FUN_004C0DB0();
    AreaText& FUN_004C2AB0(const AreaText&);
    AreaText* FUN_004C36C0(const wchar_t*);
public:
    struct { int allocator; wchar_t buffer[8]; unsigned size, capacity; } storage;
    std::wstring& value() { return *reinterpret_cast<std::wstring*>(&storage); }
    __forceinline AreaText() { FUN_004C0D90(); }
    __forceinline AreaText(const wchar_t* s) { FUN_004C2480(s); }
    __forceinline ~AreaText() { FUN_004C0DB0(); }
    __forceinline AreaText& operator=(const AreaText& s) { return FUN_004C2AB0(s); }
    __forceinline AreaText* append(const wchar_t* s) { return FUN_004C36C0(s); }
    AreaText FUN_004C3BC0();
};

class EmptyAreaText : public AreaText {
public:
    explicit __forceinline EmptyAreaText(const wchar_t* s) : AreaText(s) {}
};
typedef char AreaText_size_matches_header[sizeof(AreaText) == sizeof(ECBase::ECString) ? 1 : -1];

class LocString {
public:
    unsigned char resolved;
    unsigned stringId;
    AreaText text;
    unsigned char tlkFlag, hasText, isLiteral;
    LocString();
    const AreaText& GetText();
};

class CResRef {
public:
    char data[65];
    __forceinline CResRef(char* s) { FromCString(s); }
    void* FromCString(char*);
};

class CResGFF {
public:
    int ReadFieldINT(unsigned*, char*, int*, int);
    unsigned ReadFieldDWORD(void*, char*, int*, unsigned);
    unsigned char ReadFieldBYTE(unsigned*, char*, int*, unsigned);
    unsigned short ReadFieldWORD(unsigned*, char*, int*, unsigned short);
    float ReadFieldFLOAT(unsigned*, char*, int*, float);
    AreaText ReadFieldCExoString(unsigned*, char*, int*, const AreaText&);
    LocString ReadFieldCExoLocString(unsigned*, char*, int*, const LocString&);
    ResRef ReadFieldCResRef(unsigned*, char*, int*, const CResRef&);
    int GetList(void*, unsigned*, char*);
    unsigned GetListCount(void*);
    int GetListElement(unsigned*, void*, unsigned);
};

class AIEventList {
public:
    int PushBack(void*);
};

namespace SmartData {
    template<class T> struct AttributeArgument { typedef const T& type; };
    template<> struct AttributeArgument<int> { typedef int type; };
    template<class T> class Attribute {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual void Set(typename AttributeArgument<T>::type);
    };
}

class CCArea {
public:

    struct ExpansionEntry {
        LocString name;
        int id;
    };
    struct StageEntry {
        Vector3 position, direction;
        AreaText tag, resource;
    };
    char pad0[0x18];
    CResGFF gff;
    char pad1[0x13c - 0x19];
    AreaText comments;
    LocString areaName;
    AreaText tag;
    int* info;
    char pad3[0x1bc - 0x1a0];
    AIEventList expansions;
    char pad4[0x238 - 0x1bd];
    unsigned short loadScreenId;
    char pad5[0x38c - 0x23a];
    AreaText eventScriptName;
    char pad6[0x424 - 0x3a8];
    AreaText reverbPreset, musicPreset;
    char pad7[0x4a8 - 0x45c];
    SmartData::Attribute<AreaText> nameAttribute;
    char pad8[0x4fc - 0x4ac];
    SmartData::Attribute<int> northAttribute;
    char pad9[0x660 - 0x500];
    unsigned flags;
    char pad10[8];
    unsigned noRest;
    char pad11[0x6a0 - 0x670];
    std::vector<StageEntry> stages;
    int ReadAreaFields(unsigned*);
};

template<> void std::vector<CCArea::StageEntry>::push_back(const CCArea::StageEntry&);

// FUNCTION: 0x00682A70
int CCArea::ReadAreaFields(unsigned* are_gff) {
    int success;
    unsigned element;
    struct {
        unsigned handle;
        char label[16];
    } list;
    info[0] = gff.ReadFieldINT(are_gff, "ID", &success, 0);
    info[1] = gff.ReadFieldINT(are_gff, "Creator_ID", &success, 0);
    info[2] = gff.ReadFieldDWORD(are_gff, "Version", &success, 0);
    comments = gff.ReadFieldCExoString(are_gff, "Comments", &success, EmptyAreaText(L""));

    if (gff.GetList(&list, are_gff, "Expansion_List") == 1) {
        int count = gff.GetListCount(&list);
        for (int i = 0; i < count; ++i) {
            gff.GetListElement(&element, &list, i);
            ExpansionEntry* expansion = new ExpansionEntry;
            if (!expansion)
                return 0;
            expansion->id = gff.ReadFieldINT(&element, "Expansion_ID", &success, 0);
            expansions.PushBack(expansion);
        }
    }

    AreaText script;
    gff.ReadFieldCResRef(are_gff, "OnHeartbeat", &success, CResRef("")).ToString(&script);
    gff.ReadFieldCResRef(are_gff, "OnUserDefined", &success, CResRef("")).ToString(&script);
    gff.ReadFieldCResRef(are_gff, "OnEnter", &success, CResRef("")).ToString(&script);
    gff.ReadFieldCResRef(are_gff, "OnExit", &success, CResRef("")).ToString(&script);
    gff.ReadFieldCResRef(are_gff, "ScriptResRefID", &success, CResRef("")).ToString(&script);

    eventScriptName = script;
    areaName = gff.ReadFieldCExoLocString(are_gff, "Name", &success, LocString());
    nameAttribute.Set(areaName.GetText());

    AreaText rawTag = gff.ReadFieldCExoString(are_gff, "Tag", &success, EmptyAreaText(L""));
    tag = rawTag.FUN_004C3BC0();

    flags = gff.ReadFieldDWORD(are_gff, "Flags", &success, 0);
    const unsigned previousNoRest = noRest;
    noRest = gff.ReadFieldBYTE(are_gff, "NoRest", &success, previousNoRest);
    loadScreenId = gff.ReadFieldWORD(are_gff, "LoadScreenID", &success, 0);

    if (gff.GetList(&list, are_gff, "StageList") == 1) {
        int count = gff.GetListCount(&list);
        for (int i = 0; i < count; ++i) {
            gff.GetListElement(&element, &list, i);
            StageEntry entry;
            entry.position.x = gff.ReadFieldFLOAT(&element, "XPosition", &success, 0);
            entry.position.y = gff.ReadFieldFLOAT(&element, "YPosition", &success, 0);
            entry.position.z = gff.ReadFieldFLOAT(&element, "ZPosition", &success, 0);

            Quaternion q(0, 0, 0, 1);
            q.x = gff.ReadFieldFLOAT(&element, "XOrientation", &success, 0);
            q.y = gff.ReadFieldFLOAT(&element, "YOrientation", &success, 0);
            q.z = gff.ReadFieldFLOAT(&element, "ZOrientation", &success, 0);
            q.w = gff.ReadFieldFLOAT(&element, "WOrientation", &success, 1);

            AxisVector3 out;
            const Vector3& direction = *q.GetYAxis(reinterpret_cast<Vector3*>(&out));
            entry.direction.x = direction.x;
            entry.direction.y = direction.y;
            entry.direction.z = direction.z;

            ResRef resource = gff.ReadFieldCResRef(&element, "TemplateResRef", &success, CResRef(""));
            resource.ToString(&entry.resource);
            entry.resource.append(L".stg");
            entry.tag = gff.ReadFieldCExoString(&element, "Tag", &success, EmptyAreaText(L""));
            stages.push_back(entry);
        }
    }

    northAttribute.Set(gff.ReadFieldINT(are_gff, "North", &success, 0));
    reverbPreset = gff.ReadFieldCExoString(are_gff, "ReverbPreset", &success, EmptyAreaText(L""));
    musicPreset = gff.ReadFieldCExoString(are_gff, "MusicPreset", &success, EmptyAreaText(L""));

    return 1;
}

