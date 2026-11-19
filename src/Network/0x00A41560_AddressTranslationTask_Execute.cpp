struct hostent;
extern "C" __declspec(dllimport) hostent* __stdcall gethostbyname(const char* name);

namespace Multithreading {

class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual Task* RemoveFromQueue(void* owner);
    virtual int GetStageCount();
};

}

struct NetHolder {
    int pad[0x32];
    void* sub;
};

class AddressTranslationTask : public Multithreading::Task {
public:
    virtual ~AddressTranslationTask();
    virtual int Execute(float unused);
    int pad4[5];
    NetHolder* holder18;
    int unk1C;
    int unk20[5];
    unsigned unk34;
};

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
