namespace std {
struct _Nonscalar_ptr_iterator_tag {};
template<class T, class A, class Tag> void _Destroy_range(T first, T last, A& al, Tag tag);
}

namespace ECMemory {
void operator_delete(void* p);
}

namespace Pathfinding {
struct BlockVec {
    int hdr;
    void* first;
    void* last;
    int end;
};

class MapAbstractionBuilder {
public:
    int unk00;
    void* ptr04;
    int unk08;
    int unk0C;
    BlockVec v10;
    BlockVec v20;
    ~MapAbstractionBuilder();
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A48870
MapAbstractionBuilder::~MapAbstractionBuilder()
{
    std::_Nonscalar_ptr_iterator_tag tag;
    int zero = 0;
    BlockVec* a = &v20;
    if (a->first != 0) {
        std::_Destroy_range(a->first, a->last, *a, tag);
        ECMemory::operator_delete(a->first);
    }
    a->first = (void*)zero;
    a->last = (void*)zero;
    a->end = zero;
    BlockVec* b = &v10;
    if (b->first != 0) {
        std::_Destroy_range(b->first, b->last, *b, tag);
        ECMemory::operator_delete(b->first);
    }
    b->first = (void*)zero;
    b->last = (void*)zero;
    b->end = zero;
    if (ptr04 != 0) {
        ECMemory::operator_delete(ptr04);
    }
    ptr04 = (void*)zero;
    unk08 = zero;
    unk0C = zero;
}
