#include <memory>
#include <xutility>
#include <new>
#include "ECBase/ECString.h"
#include "ScriptVariableKey.h"
#include "CScriptLocation.h"
namespace Gff4 { class GenericRef; }
#define GetStructField(id) GetStructField(id); \
    BlockRef GetGenericListField(unsigned int field); \
    BlockRef* GetGenericListElement(GenericRef* result, unsigned int index); \
    unsigned int GetListCount(); \
    ECBase::ECString GetStringById(unsigned int field, const wchar_t* const& fallback); \
    unsigned int GetRawDword(unsigned int field, const unsigned int* fallback); \
    __declspec(noalias) float GetFloat(unsigned int field, const float* fallback); \
    BlockRef ResolveStruct(); \
    unsigned int GetStructLabel()
// Command.h still carries its own std::wstring (CommandWString here); the key and its names are ECBase::ECString.
#define wstring CommandWString
#include "Command.h"
#undef wstring
#undef GetStructField

namespace Gff4 {
class GenericRef {
public:
    Block* block;
    unsigned offset;
};
}

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    virtual ~CScriptEvent();
    int type;
    unsigned creator, target;
    ECBase::ECString ownScript;
    void* resourceNames;
    void* attachedPointers;
};

class SaveCommand : public Command {
public:
    ~SaveCommand() { FreeData(); }
};

class __declspec(align(16)) SaveLocation : public CScriptLocation {
public:
    ~SaveLocation();
};

class ScriptVariableTable {
public:
    unsigned char GetTypeForSaveLabel(unsigned int);
    ScriptVariableNames* GetVariableNames();
    void ReadFromSave(Gff4::BlockRef* save, int create, bool flag);
    void ReadFromSaveFixedList(Gff4::BlockRef* save, int create, bool flag);
    void ForScript_SetLocalInt(const ScriptVariableKey&, int, int, bool);
    void ForScript_SetLocalFloat(const ScriptVariableKey&, float, int, bool);
    void ForScript_SetLocalString(const ScriptVariableKey&, const ECBase::ECString&, int, bool);
    void ForScript_SetLocalObject(const ScriptVariableKey&, unsigned, int, bool);
    void ForScript_SetLocalResource(const ScriptVariableKey&, const ECBase::ECString&, int, bool);
};

__forceinline const ECBase::ECString& AsRef(const ECBase::ECString& s) { return s; }

unsigned char ScriptVariableTable::GetTypeForSaveLabel(unsigned int label)
{
    if (label == 0x31495653) {
        return 1;
    }
    if (label == 0x31465653) {
        return 2;
    }
    if (label == 0x31535653) {
        return 3;
    }
    if (label == 0x314f5653) {
        return 4;
    }
    char c = (char)(label != 0x31525653);
    c = c - 1;
    return (unsigned char)(c & 0xc);
}

// FUNCTION: 0x00705E90
void ScriptVariableTable::ReadFromSave(Gff4::BlockRef* save, int create, bool flag)
{
    if (!save->block)
        return;
    Gff4::BlockRef list = save->GetGenericListField(0x4268);
    if (list.block) {
        SaveLocation location;
        CScriptEvent event;
        SaveCommand command;
        ECBase::ECString name;
        ECBase::ECString value;
        unsigned count = list.GetListCount();
        for (unsigned i = 0; i < count; ++i) {
            Gff4::GenericRef generic;
            Gff4::BlockRef element = list.GetGenericListElement(&generic, i)->ResolveStruct();
            
            name = element.GetStringById(0x4269, 0);
            unsigned char type = GetTypeForSaveLabel(element.GetStructLabel());
            unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
            ScriptVariableKey& key = *reinterpret_cast<ScriptVariableKey*>(keyStorage);
            key.ScriptVariableKey_wstring(GetVariableNames(), &name, 1);
            switch (type) {
            case 1: {
                unsigned fallback = 0;
                int n = element.GetRawDword(0x426b, &fallback);
                ForScript_SetLocalInt(key, n, create, flag);
                break;
            }
            case 2: {
                unsigned fallback = 0;
                float f = element.GetFloat(0x426b, reinterpret_cast<float*>(&fallback));
                ForScript_SetLocalFloat(key, f, create, flag);
                break;
            }
            case 3:
                value = element.GetStringById(0x426b, 0);
                ForScript_SetLocalString(key, value, create, flag);
                break;
            case 4: {
                unsigned fallback = 0;
                unsigned id = element.GetRawDword(0x426b, &fallback);
                ForScript_SetLocalObject(key, id, create, flag);
                break;
            }
            case 12: {
                ECBase::ECString resource(AsRef(element.GetStringById(0x426b, 0)));
                ForScript_SetLocalResource(key, resource, create, flag);
                break;
            }
            }
        }
    } else {
        ReadFromSaveFixedList(save, create, flag);
    }
}
