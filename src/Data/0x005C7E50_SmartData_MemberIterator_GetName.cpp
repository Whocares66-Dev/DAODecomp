namespace SmartData {

struct MemberIteratorNode {
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void VSlot2();
    virtual void VSlot3();
    virtual void VSlot4();
    virtual void VSlot5();
    virtual void VSlot6();
    virtual void* GetNameForKey(unsigned int key);
};

class MemberIterator {
public:
    int unk0;
    MemberIteratorNode* unk4;
    unsigned int GetKey();
    void* GetName();
};

}

extern int g_emptyString;

// FUNCTION: 0x005C7E50
void* SmartData::MemberIterator::GetName()
{
    if (unk4 != 0) {
        return unk4->GetNameForKey(GetKey());
    }
    return &g_emptyString;
}
