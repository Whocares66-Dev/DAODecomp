#include <string.h>

struct Links {
    Links* next;
    Links* prev;
    __forceinline Links() { memset(this, 0, sizeof(*this)); }
};

struct FeslAllocator {
    void FUN_0041CE70(const FeslAllocator*) throw();
    __forceinline FeslAllocator(const FeslAllocator& src) { FUN_0041CE70(&src); }
};

struct CopyTag { unsigned char value; };
struct Iterator {
    Links* node;

};

__forceinline Iterator iterator(Links* p) { Iterator it = { p }; return it; }

struct List {
    Links head;
    FeslAllocator allocator;

    void FUN_00438740(Iterator position, Iterator first, Iterator last, CopyTag) throw();
    __forceinline List(const List& other) throw() : allocator(other.allocator)
    {
        head.next = &head;
        head.prev = &head;
        FUN_00438740(iterator(&head), iterator(other.head.next), iterator(const_cast<Links*>(&other.head)), CopyTag());
    }
};

namespace Fesl {
class FeslDate {
public:
    virtual ~FeslDate() throw() {}
    unsigned char month, day;
    unsigned short year;
};

class FeslDateTime : public FeslDate {
public:
    unsigned char hour, minute, second;
};
}

// The two unnamed polymorphic types are identified by their vftables.
extern const int PTR_FUN_00AE5664, PTR_FUN_00AE5684;
template<const int& Table> struct ReceiverForVtable;

template<> struct ReceiverForVtable<PTR_FUN_00AE5664> {
    virtual ~ReceiverForVtable();
    List entries;
    __forceinline ReceiverForVtable(const ReceiverForVtable& other) throw() : entries(other.entries) {}
};

struct Text32 { char text[32]; };
template<> struct ReceiverForVtable<PTR_FUN_00AE5684> {
    virtual ~ReceiverForVtable();
    Text32 group, name;
    int count;
    int unk48, unk4C, unk50, unk54;
    Fesl::FeslDateTime date;
    ReceiverForVtable<PTR_FUN_00AE5664> list;

    ReceiverForVtable(const ReceiverForVtable& other);
};

typedef ReceiverForVtable<PTR_FUN_00AE5684> Record;

// Copies the achievement record, including its timestamp and linked entries.
// FUNCTION: 0x00439DA0
Record::ReceiverForVtable(const Record& other)
    : group(other.group), name(other.name), count(other.count),
      unk48(other.unk48), unk4C(other.unk4C), unk50(other.unk50), unk54(other.unk54),
      date(other.date), list(other.list)
{
}
