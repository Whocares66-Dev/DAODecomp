// Candidate for 0x006A0480 AttackRecord::GetTarget.

class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class AttackRecord {
public:
    int unk0;
    unsigned int targetId;
    static void* __stdcall GetTarget(void* record);
};

// FUNCTION: 0x006A0480
void* __stdcall AttackRecord::GetTarget(void* record)
{
    if (record == 0)
        return 0;
    unsigned int id = ((AttackRecord*)record)->targetId;
    record = (void*)id;
    return g_clientExoApp->GetObjectById((unsigned int)record);
}
