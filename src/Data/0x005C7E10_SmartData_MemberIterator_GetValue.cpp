namespace SmartData {

extern int g_nullAttribute;

struct MemberIteratorNode {
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void* GetValue();
};

class MemberIterator {
public:
    int unk0;
    int unk4;
    MemberIteratorNode* unk8;
    void* GetValue();
};

}

// FUNCTION: 0x005C7E10
void* SmartData::MemberIterator::GetValue()
{
    if (unk8 != 0) {
        void* v = unk8->GetValue();
        if (v != 0) {
            return v;
        }
    }
    return &g_nullAttribute;
}
