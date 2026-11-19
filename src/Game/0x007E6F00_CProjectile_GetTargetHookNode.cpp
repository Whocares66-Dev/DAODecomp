struct NodeBase {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0A(); virtual void s0B();
    virtual void s0C(); virtual void s0D(); virtual void s0E(); virtual void s0F();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s1A(); virtual void s1B();
    virtual void s1C(); virtual void s1D(); virtual void s1E();
    virtual int GetHook(int hook);
};

struct Owner {
    char pad0[4];
    NodeBase* node;
};

struct Ret {
    char pad0[0x18];
    Owner* owner;
};

struct Base70 {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0A(); virtual void s0B();
    virtual void s0C(); virtual void s0D(); virtual void s0E(); virtual void s0F();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual Ret* GetRet();
};

struct GameObject {
    char pad0[0x70];
    Base70 sub70;
};

struct CClientExoApp {
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

struct CProjectile {
    char pad0[0x4a8];
    int targetHook;
    char pad1[0x4c0 - 0x4ac];
    unsigned int targetId;

    int GetTargetHookNode();
};

// FUNCTION: 0x007E6F00
int CProjectile::GetTargetHookNode()
{
    int result = 0;
    GameObject* obj = (GameObject*)g_clientExoApp->GetObjectById(targetId);
    if (obj != 0) {
        Ret* r = obj->sub70.GetRet();
        if (r != 0) {
            NodeBase* node = r->owner->node;
            if (node != 0) {
                int hook = node->GetHook(targetHook);
                if (hook == 0) {
                    targetHook = 1;
                    hook = node->GetHook(1);
                }
                result = hook;
            }
        }
    }
    return result;
}
