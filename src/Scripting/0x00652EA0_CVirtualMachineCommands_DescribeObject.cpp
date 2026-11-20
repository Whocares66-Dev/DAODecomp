#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class CTlkTable {
public:
    int pad0[7];
    unsigned char unk1C;
    void GetString(int id, std::wstring* out, int flag);
};

extern CTlkTable* g_tlkTable;
extern unsigned char DAT_00AF1110;

struct GameObjectData {
    char pad[0xb8];
    std::wstring name;
};

class GameObject {
public:
    virtual int vf00();
    virtual int vf04();
    virtual int vf08();
    virtual int vf0C();
    virtual int vf10();
    virtual int vf14();
    virtual GameObjectData* vf18();
    virtual int vf1C();
    virtual int vf20();
    virtual int vf24();
    virtual int vf28();
    virtual int vf2C();
    virtual int vf30();
};

class CClientExoApp {
public:
    GameObject* GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

static __forceinline void SetTlkFlagAndGet(CTlkTable* t, unsigned char flag, int id, std::wstring* out)
{
    t->unk1C = flag;
    t->GetString(id, out, 0);
}

#define TlkGet(id, out) SetTlkFlagAndGet(g_tlkTable, DAT_00AF1110, id, out)

#define FINISH2 \
    *second = t; \
    labOut[0] = first; \
    valOut[0] = second; \
    labOut[1] = third; \
    valOut[1] = fourth;

class CVirtualMachineCommands {
public:
    int pad0[3];
    void DescribeObject(unsigned int objectId, int* status, std::wstring** outLabel, std::wstring** outValue);
};

// FUNCTION: 0x00652EA0
void CVirtualMachineCommands::DescribeObject(unsigned int objectId, int* status, std::wstring** outLabel, std::wstring** outValue)
{
#define valOut outValue
#define labOut outLabel
    GameObject* obj = g_clientExoApp->GetGameObjectById(objectId);
    std::wstring* fourth;
    std::wstring* third;
    std::wstring* second = 0;
    std::wstring* first;
    if (obj == 0) {
        *status = 0;
        return;
    }
    first = new std::wstring;
    second = new std::wstring;
    third = new std::wstring;
    fourth = new std::wstring;
    std::wstring s1;
    TlkGet(0x3c6, &s1);
    *first = s1;
    std::wstring s2;
    TlkGet(0x1bd3, &s2);
    *third = s2;
    if (obj->vf1C()) {
        std::wstring t;
        TlkGet(0xbe9, &t);
        *second = t;
        *status = 1;
        *labOut = first;
        *valOut = second;
        delete third;
        delete fourth;
    } else if (obj->vf08()) {
        std::wstring t;
        TlkGet(0x1ccd, &t);
        *second = t;
        *status = 1;
        *labOut = first;
        *valOut = second;
        delete third;
        delete fourth;
    } else if (obj->vf18() != 0) {
        *fourth = obj->vf18()->name;
        *status = 2;
        if (obj->vf10()) {
            std::wstring t;
            TlkGet(0x1c49, &t);
            *second = t;
        } else if (obj->vf14()) {
            std::wstring t;
            TlkGet(0x19ba, &t);
            *second = t;
        } else if (obj->vf30()) {
            std::wstring t;
            TlkGet(0x19bc, &t);
            *second = t;
        } else if (obj->vf28()) {
            std::wstring t;
            TlkGet(0x1bff, &t);
            *second = t;
        } else if (obj->vf24()) {
            std::wstring t;
            TlkGet(0xbea, &t);
            *second = t;
        } else if (obj->vf0C()) {
            std::wstring t;
            TlkGet(0xbeb, &t);
            *second = t;
        } else {
            std::wstring t;
            TlkGet(0xbec, &t);
            *second = t;
        }
        labOut[0] = first;
        valOut[0] = second;
        labOut[1] = third;
        valOut[1] = fourth;
    } else {
        std::wstring t;
        TlkGet(0xbec, &t);
        *second = t;
        *status = 1;
        *labOut = first;
        *valOut = second;
        delete third;
        delete fourth;
    }
}
