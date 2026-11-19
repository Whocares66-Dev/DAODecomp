// Candidate for 0x005C7DF0 SmartData::MemberIterator::GetKey.

namespace SmartData {

struct MemberIteratorNode {
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual unsigned int unk0C();
};

class MemberIterator {
public:
    unsigned int GetKey();
    int unk0;
    int unk4;
    MemberIteratorNode* unk8;
};

}

// FUNCTION: 0x005C7DF0
unsigned int SmartData::MemberIterator::GetKey()
{
    if (this->unk8 != 0)
        return this->unk8->unk0C();
    return 0;
}
