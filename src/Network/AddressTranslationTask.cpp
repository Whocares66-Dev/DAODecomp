#include "../../include/AddressTranslationTask.h"

struct hostent;

extern "C" __declspec(dllimport) hostent* __stdcall gethostbyname(const char* name);

// From src/Network/0x00A41560_AddressTranslationTask_Execute.cpp
#define unk34 (*(unsigned*)&unk1C.cap18)
#define unk20 unk1C.buf
// FUNCTION: 0x00A41560
int AddressTranslationTask::Execute(float unused)
{
    void* obj = holder18->sub;
    char* name;
    if (unk34 >= 0x10) {
        name = *(char**)unk20;
    } else {
        name = (char*)unk20;
    }
    hostent* phVar2 = gethostbyname(name);
    int result;
    if (obj != 0) {
        void** vt = *(void***)obj;
        ((void (__thiscall*)(void*, hostent*))vt[0x13c / 4])(obj, phVar2);
        result = 3;
    } else {
        result = 5;
    }
    ((void (__thiscall*)(void*, int))(*(void***)this)[0])(this, 1);
    return result;
}

#undef unk34
#undef unk20

// From src/Network/0x00A415C0_AddressTranslationTask_AddressTranslationTask.cpp
// FUNCTION: 0x00A415C0
AddressTranslationTask::AddressTranslationTask(NetHolder* owner, const NetworkStrings::string& hostName)
    : Multithreading::Task(4)
{
    holder18 = owner;
    unk1C.assign(hostName, 0, 0xffffffff);
}


