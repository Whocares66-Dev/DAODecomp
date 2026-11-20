namespace ECMemory { void operator_delete(void*); }
namespace std { template<class T> struct list { void _Tidy(); }; }
namespace stdext {
class _Hash {
public:
    void clear();
    int pad0[5];
    void* buckets;
    int unk18;
    int unk1C;
};
}
// FUNCTION: 0x00749CD0 stdext::_Hash::clear
void stdext::_Hash::clear() {
    if (buckets) ECMemory::operator_delete(buckets);
    buckets = 0;
    unk18 = 0;
    unk1C = 0;
    ((std::list<int>*)((char*)this + 4))->_Tidy();
}
