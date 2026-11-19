#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};

template<class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    void _Tidy() throw();
};
}

class Core {
public:
    void* VectorAt(unsigned int index);
};

class CCArea;

class CCObject {
public:
    CCArea* Area();
};

class ScriptBackend {
public:
    void GetNearestObjects(std::vector<void*>* out, CCObject* obj, int a, int b, std::wstring* tag, int c, int d, int e, int f, int type);
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopString(std::wstring* out);
    int StackPopInteger(int* value);
    int StackPushObject(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETSINGLENEARESTOBJECTBYTAG(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066DB20
int ScriptCommand::GETSINGLENEARESTOBJECTBYTAG(int, int)
{
    int result = -1;
    std::wstring tag;
    unsigned int objId;
    int type;
    std::vector<void*> objs;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&type) == 0)
        return -639;
    CCObject* obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0) {
        ScriptBackend* area = (ScriptBackend*)obj->Area();
        if (area != 0) {
            area->GetNearestObjects(&objs, obj, -1, 1, &tag, -1, 0, 0, 0, type);
            if (objs.first != 0) {
                int count = ((int)objs.last - (int)objs.first) >> 2;
                if (count != 0)
                    result = *(int*)((Core*)&objs)->VectorAt(0);
            }
            objs._Tidy();
        }
    }
    if (g_pVirtualMachine->StackPushObject(result) == 0)
        return -638;
    return 0;
}
