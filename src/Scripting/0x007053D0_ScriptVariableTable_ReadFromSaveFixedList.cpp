#include <memory>
#include <xutility>
#include <new>
// Both headers declare their own VC8 string and vector layouts.
#include "ECBase/ECString.h"
#include "ScriptVariableKey.h"
#include "CScriptLocation.h"
// Command.h supplies the BlockRef layout. Add the list accessors used by this reader.
namespace Gff4 { class GenericRef; }
#define GetStructField(id) GetStructField(id); \
    BlockRef GetStructListField(unsigned int idValue); \
    GenericRef GetGenericRefField(unsigned int idValue); \
    unsigned int GetListCount(); \
    BlockRef GetStructListElement(unsigned int index); \
    ECBase::ECString GetStringById(unsigned int idValue, void* defaultValue)
// Command.h still carries its own std::wstring (CommandWString here); the key and its names are ECBase::ECString.
#define wstring CommandWString
#include "Command.h"
#undef wstring
#undef GetStructField

namespace Gff4 {
class GenericRef {
public:
    int unk0;
    int unk4;
    float GetFloat();
    int GetInt32();
    ECBase::ECString GetWideString();
};

}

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

class SaveCommand : public Command {
public:
    ~SaveCommand() { FreeData(); }
};
class Stub {
public:
    void NoOp();
    void* GetDword_0xD0();
};
class __declspec(align(16)) SaveLocation : public CScriptLocation {
public:
    ~SaveLocation() { reinterpret_cast<Stub*>(this)->NoOp(); }
};

class ScriptVariableTable {
public:
    void ReadFromSaveFixedList(int* param_1, int param_2, bool param_3);
    void ForScript_SetLocalInt(const void* key, int value, int create, bool flag);
    void ForScript_SetLocalFloat(const void* key, float value, int create, bool flag);
    void ForScript_SetLocalString(void* name, ECBase::ECString* value, int create, bool flag);
    void ForScript_SetLocalObject(void* name, int value, int create, bool flag);
    void ForScript_SetLocalResource(void* name, ECBase::ECString* value, int create, bool flag);
    std::vector<void*> byType[13];
    int unkD0;
};

__forceinline const ECBase::ECString& AsRef(const ECBase::ECString& s) { return s; }

// FUNCTION: 0x007053D0
void ScriptVariableTable::ReadFromSaveFixedList(int* param_1, int param_2, bool param_3)
{
    if (*param_1 != 0) {
        Gff4::BlockRef fieldList = ((Gff4::BlockRef*)param_1)->GetStructListField(0x4268);
        if (fieldList.block != 0) {
            SaveLocation loc;
            CScriptEvent ev;
            SaveCommand cmd;
            ECBase::ECString name;
            ECBase::ECString value;
            unsigned int count = fieldList.GetListCount();
            unsigned int i = 0;
            if (count > 0) {
                int def = 0;
                do {
                    Gff4::BlockRef elem = fieldList.GetStructListElement(i);
                    {
                        int defaultValue = 0;
                        name = elem.GetStringById(0x4269, &defaultValue);
                    }
                    unsigned char kind = elem.GetUInt8(0x426a, (unsigned char*)&def);
                    Gff4::GenericRef gref = elem.GetGenericRefField(0x426b);
                    unsigned int keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned int)];
                    ScriptVariableKey& key = *(ScriptVariableKey*)keyStorage;
                    key.ScriptVariableKey_wstring(reinterpret_cast<Stub*>(this)->GetDword_0xD0(), &name, 1);
                    switch (kind) {
                    case 1: {
                        int v = gref.GetInt32();
                        ForScript_SetLocalInt(&key, v, param_2, param_3);
                        break;
                    }
                    case 2: {
                        float f = gref.GetFloat();
                        ForScript_SetLocalFloat(&key, f, param_2, param_3);
                        break;
                    }
                    case 3: {
                        value = gref.GetWideString();
                        ForScript_SetLocalString(&key, &value, param_2, param_3);
                        break;
                    }
                    case 4: {
                        int v = gref.GetInt32();
                        ForScript_SetLocalObject(&key, v, param_2, param_3);
                        break;
                    }
                    case 12: {
                        ECBase::ECString res(AsRef(gref.GetWideString()));
                        ForScript_SetLocalResource(&key, &res, param_2, param_3);
                        break;
                    }
                    }
                    i = i + 1;
                } while (i < count);
            }
        }
    }
}
