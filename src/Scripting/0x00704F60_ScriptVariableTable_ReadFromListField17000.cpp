// Command.h still carries its own std::wstring (CommandWString here); the key and its names are ECBase::ECString.
#define wstring CommandWString
#include "Command.h"
#undef wstring
#include "CScriptLocation.h"
#include "Gff4/ValueRef.h"
#include "Gff4/TemplateView.h"

// Give each header's partial auxiliary declarations their own names.
#include "Gff4/StructReader.h"

#include "Gff4/ListReader.h"

#define vector KeyVector
#include "ScriptVariableKey.h"
#undef vector

struct Stub { void NoOp(); };
struct __declspec(align(16)) ScopedLocation : CScriptLocation {
    ~ScopedLocation() { reinterpret_cast<Stub*>(this)->NoOp(); }
};
struct ScopedCommand : Command {
    ~ScopedCommand() { FreeData(); }
};
struct TypedValue : Gff4::ValueRef { unsigned type; };

// MSVC passes class return values through the leading output argument.
typedef ECBase::ECString (Gff4::StructReader::*ReadName)(unsigned int, const ECBase::ECString&);
typedef ECBase::ECString (Gff4::ValueRef::*ReadValueString)();

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    virtual ~CScriptEvent();
    int type;
    unsigned creator;
    unsigned target;
    ECBase::ECString ownScript;
    void* resourceNames;
    void* attachedPointers;
};

class ScriptVariableTable {
public:
    void ReadFromListField17000(Gff4::StructReader* r, int create, bool flag);
    void* GetDword_0xD0();
    int pad_0[52];
    int unkD0;
    void ForScript_SetLocalInt(const void* key, int value, int create, bool flag);
    void ForScript_SetLocalFloat(const void* key, float value, int create, bool flag);
    void ForScript_SetLocalString(void* name, ECBase::ECString* value, int create, bool flag);
    void ForScript_SetLocalObject(void* name, int value, int create, bool flag);
    void ForScript_SetLocalPlayer(void* key, int value, int create, bool flag);
    void ForScript_SetLocalResource(void* name, ECBase::ECString* value, int create, bool flag);
};

__forceinline const ECBase::ECString& AsRef(const ECBase::ECString& s) { return s; }

__declspec(noinline) void* ScriptVariableTable::GetDword_0xD0() { return (void*)unkD0; }

// FUNCTION: 0x00704F60
void ScriptVariableTable::ReadFromListField17000(Gff4::StructReader* r, int create, bool flag)
{
    if (r->dataPtr) {
        Gff4::ListReader list;
        TypedValue v;
        r->ReadList(&list, reinterpret_cast<Gff4::TemplateView*>(r->GetTemplateView(&v))->FindFieldById(17000));
        if (list.first) {
            ScopedLocation loc;
            CScriptEvent ev;
            ScopedCommand cmd;
            ECBase::ECString name;
            ECBase::ECString strVal;
            unsigned count = list.first ? *list.first : 0;
            unsigned i = 0;
            if (count > 0) {
                unsigned char def = 0;
                do {
                    Gff4::StructReader element = list.GetStructElement(i);
                    Gff4::StructReader& e = reinterpret_cast<Gff4::StructReader&>(element);
                    name = (e.*reinterpret_cast<ReadName>(&Gff4::StructReader::ReadWStringById))(17001, ECBase::ECString());
                    Gff4::TemplateView tv2;
                    Gff4::TemplateView tv1;
                    unsigned int tw;
                    void* f1 = reinterpret_cast<Gff4::TemplateView*>(e.GetTemplateView(&tv1))->FindFieldById(17002);
                    unsigned char kind = e.ReadByte(f1, &def);
                    Gff4::Field* f = static_cast<Gff4::Field*>(reinterpret_cast<Gff4::TemplateView*>(e.GetTemplateView(&tv2))->FindFieldById(17003));
                    unsigned int ty = *e.GetFieldTypeWord(&tw, f);
                    v.offset = e.GetFieldRawDword(f);
                    v.block = reinterpret_cast<Gff4::ValueBlock*>(e.image);
                    v.unk4 = e.imageSize;
                    v.type = ty;
                    int keyStorage[sizeof(ScriptVariableKey) / sizeof(int)];
                    ScriptVariableKey& key = reinterpret_cast<ScriptVariableKey&>(keyStorage);
                    key.ScriptVariableKey_wstring(GetDword_0xD0(), &name, 1);
                    switch (kind) {
                    case 1: {
                        unsigned int val = v.ReadDword();
                        ForScript_SetLocalInt(&key, val, create, flag);
                        break;
                    }
                    case 2: {
                        float fv = v.ReadFloat();
                        ForScript_SetLocalFloat(&key, fv, create, flag);
                        break;
                    }
                    case 3:
                        strVal = (v.*reinterpret_cast<ReadValueString>(&Gff4::ValueRef::ReadString))();
                        ForScript_SetLocalString(&key, &strVal, create, flag);
                        break;
                    case 4:
                        ForScript_SetLocalObject(&key, ty == 4 ? v.ReadDword() : -1, create, flag);
                        break;
                    case 6: {
                        unsigned int val = v.ReadDword();
                        ForScript_SetLocalPlayer(&key, val, create, flag);
                        break;
                    }
                    case 12: {
                        ECBase::ECString res(AsRef((v.*reinterpret_cast<ReadValueString>(&Gff4::ValueRef::ReadString))()));
                        ForScript_SetLocalResource(&key, &res, create, flag);
                        break;
                    }
                    }
                    ++i;
                } while (i < count);
            }
        }
    }
}
