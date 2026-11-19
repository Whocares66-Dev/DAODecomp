class CCCreature;

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* text);
    ~wstring();
};
}

namespace GraphicsStructures {
class Object {
public:
    void* FindRootNodeByName(const void* name);
};
}

class AnimCtl {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1A(); virtual void vf1B();
    virtual void vf1C(); virtual void vf1D(); virtual void vf1E();
    virtual void* vf1F(int arg);
};

struct AnimLink {
    int pad0;
    AnimCtl* ctl;
};

struct AnimNode {
    char pad0[0x18];
    AnimLink* link;
};

class CCAnimBase {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual AnimNode* GetAnimation();
};

class CCCreature {
public:
    char pad0[0x70];
};

struct SyncRecord {
    CCCreature* partner;
    void* partnerNode;
    void* ownRootNode;
};

class SyncAlign {
public:
    void UpdateRecord();

    int partnerId;
    int followerId;
    CCCreature* owner;
    SyncRecord* record;
};

// FUNCTION: 0x007C17C0
void SyncAlign::UpdateRecord()
{
    if (record != 0 && record->partner != 0) {
        AnimNode* n = ((CCAnimBase*)((char*)record->partner + 0x70))->GetAnimation();
        record->partnerNode = n->link->ctl->vf1F(3);
        std::wstring name("root");
        AnimNode* n2 = ((CCAnimBase*)((char*)owner + 0x70))->GetAnimation();
        AnimCtl* c = n2->link->ctl;
        GraphicsStructures::Object* obj = c != 0 ? (GraphicsStructures::Object*)((char*)c - 8) : 0;
        record->ownRootNode = obj->FindRootNodeByName(&name);
    }
}
