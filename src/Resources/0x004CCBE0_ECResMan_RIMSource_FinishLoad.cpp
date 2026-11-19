namespace std {
struct wstring {
    wchar_t pad0[10];
    int size;
    int pad1;
    wstring(const wstring& other);
    ~wstring();
};
}

namespace Multithreading {
class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused);
    virtual void* RemoveFromQueue(void* owner);
    virtual int GetStageCount();
    int unk4;
    void* unk8;
    int unkC;
    int unk10;
    int unk14;
};

class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(Task* waiter, Task* task);
};
}

namespace ECResMan {
class ResMan {
public:
    bool IsRimRegistered(void* name);
    void LoadRim(void* name, unsigned char async, int a, int b, int offsetOverride, int c, int d);
};

ResMan* Manager();
void GpuRimName(void* name);

class RIMSource {
public:
    bool FinishLoad();

    int pad0;
    std::wstring name;
    int pad1[(0xf4 - 0x20) / 4];
    Multithreading::Task* objF4;
    int unkF8;
    int pad2[(0x10c - 0xfc) / 4];
    unsigned char unk10C;
    unsigned char unk10D;
    unsigned char unk10E;
    unsigned char unk10F;
    unsigned char unk110;
    unsigned char unk111;
    int unk114;
    int unk118;
};
}

// FUNCTION: 0x004CCBE0
bool ECResMan::RIMSource::FinishLoad()
{
    bool bVar1;
    if ((unk10C & 0x10) == 0) {
        std::wstring local(name);
        GpuRimName(&local);
        if (local.size != 0) {
            if (Manager()->IsRimRegistered(&local) == 1) {
                int iVar4 = unk118;
                int a = (int)objF4;
                int b = unkF8;
                objF4 = 0;
                unkF8 = 0;
                unk111 = 0;
                Manager()->LoadRim(&local, unk10E, a, b, -1, unk114, iVar4);
            }
        }
    }
    if (objF4 != 0) {
        if (unk10E == 1) {
            bVar1 = Multithreading::ThreadManager::Get()->QueueTask(objF4, (Multithreading::Task*)unkF8);
            objF4 = 0;
            unkF8 = 0;
        }
        else {
            objF4->unk8 = (void*)unkF8;
            int r = objF4->Execute(3.4028234663852886e+38f);
            while (r == 2) {
                r = objF4->Execute(3.4028234663852886e+38f);
            }
            bVar1 = r == 3;
            objF4 = 0;
            unkF8 = 0;
            unk111 = 0;
        }
    }
    else {
        bVar1 = true;
    }
    return bVar1;
}
