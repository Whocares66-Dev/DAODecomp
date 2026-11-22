#include "Quaternion.h"
#include "ResRef.h"

namespace std {
    class wstring {
    public:
        int allocator;
        wchar_t buffer[8];
        unsigned size, capacity;
        wstring();
        wstring(const wchar_t*);
        ~wstring();
        wstring& operator=(const wstring&);
        wstring* append(const wchar_t*);
        wstring FUN_004C3BC0();
    };
}

namespace ECBase {
    class ECString : public std::wstring {
    public:
        explicit __forceinline ECString(const wchar_t* value) : std::wstring(value) {}
    };
}

class LocString {
public:
    unsigned char resolved;
    unsigned stringId;
    std::wstring text;
    unsigned char tlkFlag, hasText, isLiteral;
    LocString();
    const std::wstring& GetText();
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
    std::wstring ReadFieldCExoString(unsigned*, char*, int*, const std::wstring&);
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

namespace std {
    template<class T> class vector {
    public:
        void push_back(const T&);
        char pad[16];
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
        std::wstring tag, resource;
    };
    char pad0[0x18];
    CResGFF gff;
    char pad1[0x13c - 0x19];
    std::wstring comments;
    LocString areaName;
    std::wstring tag;
    int* info;
    char pad3[0x1bc - 0x1a0];
    AIEventList expansions;
    char pad4[0x238 - 0x1bd];
    unsigned short loadScreenId;
    char pad5[0x38c - 0x23a];
    std::wstring eventScriptName;
    char pad6[0x424 - 0x3a8];
    std::wstring reverbPreset, musicPreset;
    char pad7[0x4a8 - 0x45c];
    SmartData::Attribute<std::wstring> nameAttribute;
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
    comments = gff.ReadFieldCExoString(are_gff, "Comments", &success, ECBase::ECString(L""));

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

    std::wstring script;
    gff.ReadFieldCResRef(are_gff, "OnHeartbeat", &success, CResRef("")).ToString(&script);
    gff.ReadFieldCResRef(are_gff, "OnUserDefined", &success, CResRef("")).ToString(&script);
    gff.ReadFieldCResRef(are_gff, "OnEnter", &success, CResRef("")).ToString(&script);
    gff.ReadFieldCResRef(are_gff, "OnExit", &success, CResRef("")).ToString(&script);
    gff.ReadFieldCResRef(are_gff, "ScriptResRefID", &success, CResRef("")).ToString(&script);

    eventScriptName = script;
    areaName = gff.ReadFieldCExoLocString(are_gff, "Name", &success, LocString());
    nameAttribute.Set(areaName.GetText());

    std::wstring rawTag = gff.ReadFieldCExoString(are_gff, "Tag", &success, ECBase::ECString(L""));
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
            entry.tag = gff.ReadFieldCExoString(&element, "Tag", &success, ECBase::ECString(L""));
            stages.push_back(entry);
        }
    }

    northAttribute.Set(gff.ReadFieldINT(are_gff, "North", &success, 0));
    reverbPreset = gff.ReadFieldCExoString(are_gff, "ReverbPreset", &success, ECBase::ECString(L""));
    musicPreset = gff.ReadFieldCExoString(are_gff, "MusicPreset", &success, ECBase::ECString(L""));

    return 1;
}
