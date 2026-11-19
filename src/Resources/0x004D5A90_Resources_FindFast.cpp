// Candidate for 0x004D5A90 Resources::FindFast.

class ECResMan {
public:
    class ResMan {
    public:
        void* FindResource();
    };
    static ResMan* __stdcall Manager(void* name, int type, int arg3, int wait);
};

class Stub {
public:
    void* SetDword_0x0(unsigned int value);
};

extern int DAT_00AF0464;

class Resources {
public:
    static void* FindFast(void* out, void* name);
};

// FUNCTION: 0x004D5A90
void* Resources::FindFast(void* out, void* name)
{
    volatile int slot = 0;
    void* result = 0;
    if (*(int*)((char*)name + 0x14) != 0)
    {
        int type = DAT_00AF0464;
        ECResMan::ResMan* mgr = ECResMan::Manager(name, type, 0, 1);
        result = mgr->FindResource();
    }
    ((Stub*)out)->SetDword_0x0((unsigned int)result);
    return out;
}
