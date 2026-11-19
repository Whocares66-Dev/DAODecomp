// Candidate for 0x00745D70 Commands::ReleaseLookAtAndProjectiles.

class Stub {
public:
    unsigned int GetDword_0x8();
    void CallVirtualSlot0(unsigned int id);
};

class CCObject {
public:
    void* GetProjectileQueue();
    unsigned int ListPopFront();
};

class CCCreature : public CCObject {
public:
    void* GetLookAt();
};

class CClientExoApp {
public:
    char pad0[0x104];
    void* projectileManager;
};

extern CClientExoApp* g_clientExoApp;

class Commands {
public:
    static void __stdcall ReleaseLookAtAndProjectiles(void* object);
};

// FUNCTION: 0x00745D70
void __stdcall Commands::ReleaseLookAtAndProjectiles(void* object)
{
    CCCreature* creature = (CCCreature*)object;
    unsigned char* lookAt = (unsigned char*)creature->GetLookAt();
    lookAt[0xe] = 0;
    CCObject* queue = (CCObject*)creature->GetProjectileQueue();
    unsigned int i = 0;
    unsigned int n = ((Stub*)queue)->GetDword_0x8();
    while (i < n) {
        unsigned int id = queue->ListPopFront();
        ((Stub*)g_clientExoApp->projectileManager)->CallVirtualSlot0(id);
        i = i + 1;
        n = ((Stub*)queue)->GetDword_0x8();
    }
}
