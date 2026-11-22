#include "../../include/CAIEvent.h"
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

class CScriptEvent {
public:
    void WriteToSave(void* handle);
    static unsigned int __cdecl DefineSaveStruct(void* context);
    CScriptEvent();
    virtual ~CScriptEvent();
    int ReadFromSave(Gff4::BlockRef* saveStruct);
    int pad[0x13];
};

struct SaveFieldType : Gff4::FieldType {
    SaveFieldType(unsigned int v) { value = v; }
    SaveFieldType(const SaveFieldType& o) { value = o.value; }
};
#define AddSaveField(t, id, type) ((t)->*reinterpret_cast<void (Gff4::Template::*)(unsigned int, SaveFieldType)>(static_cast<void (Gff4::Template::*)(unsigned int, Gff4::FieldType)>(&Gff4::Template::AddField)))(id, type)
namespace std { template<> __declspec(noinline) void vector<char*>::_Tidy() throw(); }
struct SaveItems : std::vector<void*> {
    SaveItems(unsigned int n) : std::vector<void*>(n) {}
    struct Access : std::vector<char*> { using std::vector<char*>::_Tidy; };
    ~SaveItems() throw() { reinterpret_cast<Access*>(this)->_Tidy(); }
};


struct SaveTemplateBase {
    unsigned int id;
    int a;
    int b;
    int c;
    SaveTemplateBase() { memset(this, 0, sizeof(*this)); }
};

struct SaveTemplate : SaveTemplateBase {
    SaveItems items;
    SaveTemplate(unsigned int tag) : items(0) { id = tag; }
};

// From src/AI/0x0079BDA0_CAIEvent_CAIEvent.cpp
// FUNCTION: 0x0079BDA0
CAIEvent::CAIEvent()
{
    dueDay = 0;
    dueMilliseconds = 0;
    callerId = 0xffffffff;
    targetId = 0xffffffff;
    kind = 0;
    data = 0;
}

// From src/AI/0x0079BDC0_CAIEvent_CAIEvent.cpp
// FUNCTION: 0x0079BDC0
CAIEvent::~CAIEvent() {}

// From src/AI/0x0079BDF0_CAIEvent_GetSaveStructType.cpp
// FUNCTION: 0x0079BDF0
unsigned int CAIEvent::GetSaveStructType()
{
    switch (kind) {
    case 10:
        return s_saveTemplateScript;
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 16:
        return s_saveTemplateBase;
    case 27:
        return s_saveTemplateBase;
    default:
        return s_saveTemplateBase;
    }
}

// From src/AI/0x0079BE40_CAIEvent_WriteBaseToSave.cpp
// FUNCTION: 0x0079BE40
void CAIEvent::WriteBaseToSave(Gff4::BlockRef* saveStruct)
{
    int v = dueDay;
    saveStruct->SetUInt32(0x40f7, &v);
    void* p = (void*)dueMilliseconds;
    saveStruct->SetUInt32(0x40f8, &p);
    p = (void*)callerId;
    saveStruct->SetUInt32(0x40f9, &p);
    p = (void*)targetId;
    saveStruct->SetUInt32(0x40fa, &p);
    p = (void*)kind;
    saveStruct->SetUInt32(0x40fb, &p);
}

// From src/AI/0x0079BED0_CAIEvent_WriteToSaveWithData.cpp
// FUNCTION: 0x0079BED0
void CAIEvent::WriteToSaveWithData(void* saveStruct)
{
    int local[3];
    WriteBaseToSave((Gff4::BlockRef*)saveStruct);
    if (data != 0) {
        reinterpret_cast<Gff4::BlockRef*>(saveStruct)->GetStructField(local, 0x410a);
        reinterpret_cast<CScriptEvent*>(data)->WriteToSave(local);
    }
}

// From src/AI/0x0079BF10_CAIEvent_WriteToSave.cpp
// FUNCTION: 0x0079BF10
void CAIEvent::WriteToSave(void* saveStruct)
{
    switch (kind) {
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 16:
    case 27:
        WriteBaseToSave((Gff4::BlockRef*)saveStruct);
        break;
    case 10:
    case 24:
        WriteToSaveWithData(saveStruct);
        break;
    default:
        WriteBaseToSave((Gff4::BlockRef*)saveStruct);
        break;
    }
}

// From src/AI/0x0079BF60_CAIEvent_ReadBaseFromSave.cpp
// FUNCTION: 0x0079BF60
int CAIEvent::ReadBaseFromSave(Gff4::BlockRef* saveStruct)
{
    unsigned int a = dueDay;
    dueDay = saveStruct->GetRawDword(0x40f7, &a);
    unsigned int b = dueMilliseconds;
    dueMilliseconds = saveStruct->GetRawDword(0x40f8, &b);
    callerId = saveStruct->GetRawDword(0x40f9, &callerId);
    targetId = saveStruct->GetRawDword(0x40fa, &targetId);
    b = kind;
    kind = saveStruct->GetRawDword(0x40fb, &b);
    data = 0;
    return true;
}

// From src/AI/0x0079C000_CAIEvent_ReadFromSaveWithData.cpp
// FUNCTION: 0x0079C000
int CAIEvent::ReadFromSaveWithData(Gff4::BlockRef* saveStruct)
{
    int buf[3];
    int ok = ReadBaseFromSave(saveStruct);
    CScriptEvent* ev = new CScriptEvent();
    if (ev != 0) {
        saveStruct->GetStructField(buf, 0x410a);
        ok = ok & ev->ReadFromSave((Gff4::BlockRef*)buf);
    }
    void* result = ev;
    if (ok == 0) {
        delete ev;
        result = 0;
    }
    data = result;
    return ok;
}

// From src/AI/0x0079C0C0_CAIEvent_ReadFromSave.cpp
// FUNCTION: 0x0079C0C0
int CAIEvent::ReadFromSave(Gff4::BlockRef* saveStruct)
{
    int result = 0;
    unsigned int local = 0;
    int type = saveStruct->GetRawDword(0x40fb, &local);
    switch (type) {
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 16:
    case 27:
        result = ReadBaseFromSave(saveStruct);
        break;
    case 10:
    case 24:
        result = ReadFromSaveWithData(saveStruct);
        break;
    default:
        break;
    }
    return result;
}

// From src/AI/0x0079C140_CAIEvent_DefineSaveStruct.cpp
// FUNCTION: 0x0079C140
void CAIEvent::DefineSaveStruct(void* templ, void* registry)
{
    Gff4::Template* t = (Gff4::Template*)templ;
    AddSaveField(t, 0x40f7, SaveFieldType(4));
    AddSaveField(t, 0x40f8, SaveFieldType(4));
    AddSaveField(t, 0x40f9, SaveFieldType(4));
    AddSaveField(t, 0x40fa, SaveFieldType(4));
    AddSaveField(t, 0x40fb, SaveFieldType(4));
}

// From src/AI/0x0079C1B0_CAIEvent_DefineScriptEventSaveStruct.cpp
// FUNCTION: 0x0079C1B0
void __cdecl CAIEvent::DefineScriptEventSaveStruct(void* templ, void* registry)
{
    DefineSaveStruct(templ, registry);
    AddSaveField((Gff4::Template*)templ, 0x410a, SaveFieldType(CScriptEvent::DefineSaveStruct(registry) | 0x40000000));
}

// From src/AI/0x0079C1F0_CAIEvent_RegisterSaveStructs.cpp
// FUNCTION: 0x0079C1F0
void CAIEvent::RegisterSaveStructs(Gff4::RootedFile* registry)
{
    SaveTemplate a(0x53414245);
    DefineSaveStruct(&a, registry);
    s_saveTemplateBase = registry->AddTemplate(&a);
    SaveTemplate b(0x52435345);
    DefineScriptEventSaveStruct(&b, registry);
    s_saveTemplateScript = registry->AddTemplate(&b);
}
