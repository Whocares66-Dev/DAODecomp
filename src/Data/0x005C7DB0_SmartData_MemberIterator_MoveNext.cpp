// Candidate for 0x005C7DB0 SmartData::MemberIterator::MoveNext.

namespace SmartData {

struct MemberNode {
    virtual void Slot0();
    virtual void Advance();
};

class MemberIterator {
public:
    int unk0;
    int unk4;
    MemberNode* current;
    void MoveNext();
};

}

// FUNCTION: 0x005C7DB0
void SmartData::MemberIterator::MoveNext()
{
    if (current != 0) {
        current->Advance();
    }
}
