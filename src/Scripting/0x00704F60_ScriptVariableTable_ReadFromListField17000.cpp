namespace std {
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

namespace Gff4 {
struct TemplateView {
    int unk0, unk4;
    void* record;
    void* fields;
    void* FindFieldById(unsigned int fieldId);
};
struct ValueRef {
    void* image;
    unsigned imageSize;
    unsigned offset;
    int type;
    unsigned int ReadDword();
    float ReadFloat();
    std::wstring ReadString();
};
struct StructReader;
struct ListReader {
    unsigned* dataPtr;
    void* image;
    int a, b;
    StructReader GetStructElement(unsigned int index);
};
struct StructReader {
    void* image;
    unsigned imageSize;
    int unk8;
    void* dataPtr;
    TemplateView* GetTemplateView(void* out);
    void* ReadList(void* field, void* out);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
    std::wstring ReadWStringById(unsigned int fieldId, const std::wstring& defaultText);
    unsigned int* GetFieldTypeWord(unsigned int* out, void* field);
    unsigned int GetFieldRawDword(void* field);
};
}

struct ScriptVariableKey {
    int pad[2];
    ScriptVariableKey(void* table, std::wstring* name, int mode);
};

struct Stub { void NoOp(); };

struct __declspec(align(16)) Vector4 {
    float x, y, z, w;
};

class CScriptLocation {
public:
    Vector4 position;
    Vector4 orientation;
    int area;
    CScriptLocation();
    ~CScriptLocation() { reinterpret_cast<Stub*>(this)->NoOp(); }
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
    void FreeData();
    ~Command() { FreeData(); }
};

class ScriptVariableTable {
public:
    void ReadFromListField17000(Gff4::StructReader* r, int create, bool flag);
    void* GetDword_0xD0();
    int pad_0[52];
    int unkD0;
    void ForScript_SetLocalInt(const void* key, int value, int create, bool flag);
    void ForScript_SetLocalFloat(const void* key, float value, int create, bool flag);
    void ForScript_SetLocalString(void* name, std::wstring* value, int create, bool flag);
    void ForScript_SetLocalObject(void* name, int value, int create, bool flag);
    void ForScript_SetLocalPlayer(void* key, int value, int create, bool flag);
    void ForScript_SetLocalResource(void* name, std::wstring* value, int create, bool flag);
};

__forceinline const std::wstring& AsRef(const std::wstring& s) { return s; }

__declspec(noinline) void* ScriptVariableTable::GetDword_0xD0() { return (void*)unkD0; }

// FUNCTION: 0x00704F60
void ScriptVariableTable::ReadFromListField17000(Gff4::StructReader* r, int create, bool flag)
{
    if (r->dataPtr) {
        Gff4::ListReader list;
        Gff4::ValueRef v;
        r->ReadList(&list, r->GetTemplateView(&v)->FindFieldById(17000));
        if (list.dataPtr) {
            CScriptLocation loc;
            CScriptEvent ev;
            Command cmd;
            std::wstring name;
            std::wstring strVal;
            unsigned count = list.dataPtr ? *list.dataPtr : 0;
            unsigned i = 0;
            if (count > 0) {
                unsigned char def = 0;
                do {
                    Gff4::StructReader e = list.GetStructElement(i);
                    name = e.ReadWStringById(17001, std::wstring());
                    Gff4::TemplateView tv2;
                    Gff4::TemplateView tv1;
                    unsigned int tw;
                    void* f1 = e.GetTemplateView(&tv1)->FindFieldById(17002);
                    unsigned char kind = e.ReadByte(f1, &def);
                    void* f = e.GetTemplateView(&tv2)->FindFieldById(17003);
                    unsigned int ty = *e.GetFieldTypeWord(&tw, f);
                    v.offset = e.GetFieldRawDword(f);
                    v.image = e.image;
                    v.imageSize = e.imageSize;
                    v.type = ty;
                    ScriptVariableKey key(GetDword_0xD0(), &name, 1);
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
                        strVal = v.ReadString();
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
                        std::wstring res(AsRef(v.ReadString()));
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
