// Candidate for 0x0063E530 GUI::GUIFloatyLayer::AddFloaty

class CCObject {
public:
    char pad0[4];
};

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class Floaty {
public:
    virtual void vf00();
    virtual void vf04(int a, CCObject* owner, unsigned int id);
};

struct FloatyPairRef {
    unsigned int id;
    void* ref;
    void* out;
    int pad[2];
};

namespace GUI {
class GUIFloatyLayer {
public:
    void* CreateFloaty(int kind);
    void FUN_004DB640(void** a, FloatyPairRef* b);
    unsigned int AddFloaty(CCObject* owner, int kind);
};
}

// FUNCTION: 0x0063E530
unsigned int GUI::GUIFloatyLayer::AddFloaty(CCObject* owner, int kind)
{
    static unsigned int s_lastFloatyId;
    if (owner != 0) {
        if (((SmartData::Attribute*)((char*)owner + 4))->Get() != -1) {
            s_lastFloatyId = s_lastFloatyId + 1;
            Floaty* f = (Floaty*)CreateFloaty(kind);
            if (f != 0) {
                f->vf04(1, owner, s_lastFloatyId);
                FloatyPairRef p;
                p.id = s_lastFloatyId;
                p.ref = f;
                FUN_004DB640(&p.out, &p);
            }
            return s_lastFloatyId;
        }
    }
    return 0;
}
