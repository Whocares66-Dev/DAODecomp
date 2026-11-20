// Candidate for 0x007A48B0 CSSubActionHandler::StayNearObject.

class CDataArrays {
public:
    unsigned int GetObject(unsigned int index);
    float GetFloat(unsigned int index);
    int GetFlag(unsigned int index);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
};

class SubActions {
public:
    static bool __cdecl WithinBand(const Vec4f* a, const Vec4f* b, float p3, float p4);
};

class CCObject {
public:
    int AddApproachRangedSubAction(void* owner, unsigned int targetId, int flag1, float f0, float f1, int unused, int front);
};

class GameObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual GameObj *vf18();
    int pad[0x43];
    Vec4f position;
    int pad2[0x49];
    int unk254;
};

class CSSubActionHandler {
public:
    virtual ~CSSubActionHandler();
    virtual void Initialize();
    virtual void Execute();
    virtual void vf0C();
    virtual void* vf10();
    int pad0[0x11];
    void **handlers;
    int StayNearObject(void *subAction, void *owner);
};

// FUNCTION: 0x007A48B0
int CSSubActionHandler::StayNearObject(void *subAction, void *owner)
{
    CDataArrays *arrays = *(CDataArrays **)((char *)subAction + 0x1c);
    unsigned int targetId = arrays->GetObject(0);
    GameObj *a = (GameObj *)((void *(__thiscall *)(void *))(*(void ***)owner)[4])(owner);
    GameObj *b = (GameObj *)g_clientExoApp->GetGameObjectById(targetId);
    if (a != 0) {
        int r = ((int (__thiscall *)(void *))(*(void ***)a)[0x74])(a);
        if (r != 1 && b != 0) {
            if (b->vf18() != 0) {
                GameObj *c = b->vf18();
                if (c->unk254 != a->unk254) {
                    return -1;
                }
                float range = arrays->GetFloat(0);
                Vec4f unusedPos;
                unusedPos.x = 0.0f;
                if (!SubActions::WithinBand(&a->position, &c->position, range, 0.0f)) {
                    ((CCObject *)this)->AddApproachRangedSubAction(owner, targetId, arrays->GetFlag(1), range, 0.0f, 0, 1);
                    return 0;
                }
                return 1;
            }
        }
    }
    return -7;
}
