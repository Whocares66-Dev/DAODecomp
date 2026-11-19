namespace ECResMan {
class ResMan {
public:
    void* FindResource(void* name, void* type, int arg3, bool wait);
};
ResMan* Manager();
}

class Stub {
public:
    void* SetDword_0x0(unsigned int value);
};

struct ResName {
    int pad0[5];
    int unk14;
};

class Resources {
public:
    static void* FindNoWait(void* out, void* name, unsigned int mode);
};

// FUNCTION: 0x004D5A50
void* Resources::FindNoWait(void* out, void* name, unsigned int mode)
{
    volatile int guard = 0;
    void* value = 0;
    if (((ResName*)name)->unk14 != 0)
    {
        value = ECResMan::Manager()->FindResource(name, (void*)mode, 0, false);
    }
    ((Stub*)out)->SetDword_0x0((unsigned int)value);
    return out;
}
