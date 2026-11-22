#include <windows.h>

__declspec(align(16)) struct Vector4f { float x, y, z, w; };

class CDataArrays {
public:
    char pad0[32];
    CDataArrays();
    void SetVector(unsigned int index, Vector4f* value);
    void SetInteger(int index, int value);
    void SetFlag(int index, int value);
};

class ScriptArray {
public:
    int Size();
    void* GetStructureVector();
    ~ScriptArray();
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    T& At(unsigned int index);
    void DeleteAll(bool freeStorage);
};
}

void operator_delete(void* p);

class Command {
public:
    void SetType(unsigned char t);
    int unk0;
    CDataArrays* data;
};

class CommandPool {
public:
    Command* New();
    void ReleaseCommand(Command** command);
};

class AIMaster {
public:
    char pad0[0x6c];
    CommandPool* commandHandler;
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPopArray(ScriptArray** a);
    int StackPopInteger(int* value);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int COMMANDMOVETOMULTILOCATIONS(int, int);
};

// FUNCTION: 0x00673280
int ScriptCommand::COMMANDMOVETOMULTILOCATIONS(int, int)
{
    CDataArrays* data = 0;
    ScriptArray* arr = 0;
    if (g_pVirtualMachine->StackPopArray(&arr) == 0)
        return -639;
    int b;
    ECBase::ECDynArray<float*>* elems;
    int a;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    int c = 0;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return -639;

    int count = arr->Size();
    elems = (ECBase::ECDynArray<float*>*)arr->GetStructureVector();
    AIMaster* master = g_clientExoApp->aiMaster;
    CommandPool* handler = master->commandHandler;
    Command* cmd = 0;
    if (handler != 0) {
        Command* current = handler->New();
        cmd = current;
        data = new CDataArrays();
        current->SetType(0x16);
        current->data = data;
        for (int i = 0; i < count; ++i) {
            float* p = elems->At(i);
            if (p != 0) {
                Vector4f v;
                v.x = p[0];
                v.y = p[1];
                v.z = p[2];
                data->SetVector(i + 5, &v);
            }
        }
        data->SetInteger(4, count);
        if (b >= count)
            b = count - 1;
        data->SetInteger(5, b);
        data->SetInteger(6, b);
        data->SetFlag(1, a);
        data->SetFlag(0xf, c);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (int)cmd) == 0)
        return -638;
    if (elems != 0)
        elems->DeleteAll(false);
    if (arr != 0) {
        ScriptArray* old = arr;
        old->~ScriptArray();
        operator_delete(old);
        arr = 0;
    }
    ((CommandPool*)this)->ReleaseCommand(&cmd);
    return 0;
}


