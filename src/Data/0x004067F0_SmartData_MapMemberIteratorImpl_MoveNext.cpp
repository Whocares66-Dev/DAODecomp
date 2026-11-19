namespace ECBase {
template<class T>
class ECList {
public:
    void Advance(int* pos);
};
}

namespace SmartData {

class MapMemberIteratorImpl {
public:
    int unk0;
    ECBase::ECList<int>* list;
    int pos;
    void MoveNext();
};

}

// FUNCTION: 0x004067F0
void SmartData::MapMemberIteratorImpl::MoveNext()
{
    list->Advance(&pos);
}
