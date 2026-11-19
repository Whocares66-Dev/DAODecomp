// Candidate for 0x006A1EF0 CCCreature::HeadTransform.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

class Node {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(int a);
    virtual void vf0C();
    virtual Node* FindChild(std::wstring* name);
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual Node* GetChildNode();
};

class AnimRef {
public:
    int pad0;
    Node* node;
};

class AnimBase {
public:
    int pad0[6];
    AnimRef* ref;  // 0x18
};

class SEffectsHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual AnimBase* GetAnimation();
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    SEffectsHolder effects;  // 0x070
    bool HeadTransform(int param_1);
};

// FUNCTION: 0x006A1EF0
bool CCCreature::HeadTransform(int param_1)
{
    AnimBase* anim = effects.GetAnimation();
    if (anim != 0)
    {
        Node* node = anim->ref->node;
        if (node != 0)
        {
            if (node->GetChildNode() != 0)
            {
                Node* child;
                {
                    std::wstring name(L"head");
                    child = node->GetChildNode()->FindChild(&name);
                }
                if (child != 0)
                {
                    child->vf18();
                    child->vf08(param_1);
                    return true;
                }
            }
        }
    }
    return false;
}
