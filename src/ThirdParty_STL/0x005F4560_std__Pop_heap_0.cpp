#include <algorithm>
class AddInRecord {
public:
    char data[0x2a4];
    AddInRecord(const AddInRecord&);
    AddInRecord& operator=(const AddInRecord&);
    ~AddInRecord();
    bool operator<(const AddInRecord&) const;
};
struct Predicate { int value; bool operator()(const AddInRecord&, const AddInRecord&) const; };
// FUNCTION: 0x005F4560 std::_Pop_heap
template void std::_Pop_heap(AddInRecord*, AddInRecord*, AddInRecord*, AddInRecord, Predicate, int*);
