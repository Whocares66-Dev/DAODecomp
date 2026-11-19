namespace SmartData {

struct MemberNode {
    virtual ~MemberNode();
    virtual void Advance();
};

class MemberIterator {
public:
    int unk4;
    MemberNode* current;
    virtual ~MemberIterator();
};

}

// FUNCTION: 0x005C7D90
SmartData::MemberIterator::~MemberIterator()
{
    delete current;
}
