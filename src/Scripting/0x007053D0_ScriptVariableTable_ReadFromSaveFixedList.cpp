namespace std {
template<class T> class vector {
public:
    vector();
    void _Tidy() throw() {
        if (first) {
            ::operator delete(first);
        }
        first = 0;
        last = 0;
        end = 0;
    }
    ~vector() { _Tidy(); }
    int alloc;
    T* first;
    T* last;
    T* end;
};
class wstring {
public:
    int alval;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } bx;
    unsigned int size;
    unsigned int res;
    wstring();
    wstring(const wstring& source);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

void operator delete(void*);

namespace Gff4 {
class GenericRef {
public:
    int unk0;
    int unk4;
    float GetFloat();
    int GetInt32();
    std::wstring GetWideString();
};

class BlockRef {
public:
    void* a;
    int unk4;
    int unk8;
    BlockRef GetStructListField(unsigned int id);
    GenericRef GetGenericRefField(unsigned int id);
    unsigned int GetListCount();
    BlockRef GetStructListElement(unsigned int index);
    std::wstring GetStringById(unsigned int id, float* defaultValue);
    unsigned char GetUInt8(unsigned int fieldId, unsigned char* defaultValue);
};
}

class ScriptVariableKey {
public:
    ScriptVariableKey(void* table, std::wstring* name_wstring, int mode);
    int pad[2];
};

struct __declspec(align(16)) Vector4 {
    float x, y, z, w;
};

class CScriptLocation {
public:
    Vector4 position;
    Vector4 orientation;
    int area;
    CScriptLocation();
    ~CScriptLocation();
};

class CDataArrays {
public:
    CDataArrays();
    virtual ~CDataArrays();
    char unk4[28];
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    virtual ~CScriptEvent();
    int type;
    unsigned creator;
    unsigned target;
    std::wstring ownScript;
    void* resourceNames;
    void* attachedPointers;
};

class Command {
public:
    int pad[5];
    Command();
    ~Command() { FreeData(); }
    void FreeData();
};

class ScriptVariableTable {
public:
    void ReadFromSaveFixedList(int* param_1, int param_2, bool param_3);
    void* GetDword_0xD0();
    void ForScript_SetLocalInt(const void* key, int value, int create, bool flag);
    void ForScript_SetLocalFloat(const void* key, float value, int create, bool flag);
    void ForScript_SetLocalString(void* name, std::wstring* value, int create, bool flag);
    void ForScript_SetLocalObject(void* name, int value, int create, bool flag);
    void ForScript_SetLocalResource(void* name, std::wstring* value, int create, bool flag);
    std::vector<void*> byType[13];
    int unkD0;
};

__forceinline const std::wstring& AsRef(const std::wstring& s) { return s; }

// FUNCTION: 0x007053D0
void ScriptVariableTable::ReadFromSaveFixedList(int* param_1, int param_2, bool param_3)
{
    if (*param_1 != 0) {
        Gff4::BlockRef fieldList = ((Gff4::BlockRef*)param_1)->GetStructListField(0x4268);
        if (fieldList.a != 0) {
            CScriptLocation loc;
            CScriptEvent ev;
            Command cmd;
            std::wstring name;
            std::wstring value;
            unsigned int count = fieldList.GetListCount();
            unsigned int i = 0;
            if (count > 0) {
                int def = 0;
                do {
                    Gff4::BlockRef elem = fieldList.GetStructListElement(i);
                    {
                        int defaultValue = 0;
                        name = elem.GetStringById(0x4269, (float*)&defaultValue);
                    }
                    unsigned char kind = elem.GetUInt8(0x426a, (unsigned char*)&def);
                    Gff4::GenericRef gref = elem.GetGenericRefField(0x426b);
                    ScriptVariableKey key(GetDword_0xD0(), &name, 1);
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
                        std::wstring res(AsRef(gref.GetWideString()));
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
