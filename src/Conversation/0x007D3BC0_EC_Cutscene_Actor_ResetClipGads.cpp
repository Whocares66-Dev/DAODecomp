#include "EC/Cutscene/Actor/ClipRecord.h"  // verified class header (tools/adopt.py)
#include <xutility>

namespace std {
template<class T> class vector {
public:
    char allocator;
    T* first;
    T* last;
    T* limit;
    class iterator_base {
    public:
        const vector* container;
    };
    class const_iterator : public iterator_base {
    public:
        T* ptr;
        const_iterator(T* p, const vector* v) : ptr(p) {
            _SCL_SECURE_VALIDATE(v != 0 && v->first <= p && p <= v->last);
            container = v;
        }
        T& operator*() const {
            _SCL_SECURE_VALIDATE(container != 0);
            _SCL_SECURE_VALIDATE_RANGE(ptr < container->last);
            return *ptr;
        }
        const_iterator& operator+=(int offset) {
            _SCL_SECURE_VALIDATE(container != 0);
            _SCL_SECURE_VALIDATE_RANGE(ptr + offset <= container->last && ptr + offset >= container->first);
            ptr += offset;
            return *this;
        }
    };
    class iterator : public const_iterator {
    public:
        iterator(T* p, const vector* v) : const_iterator(p, v) {}
        T& operator*() const { return **(const const_iterator*)this; }
        iterator& operator+=(int offset) {
            (*(const_iterator*)this) += offset;
            return *this;
        }
        iterator operator-(int offset) const {
            iterator tmp = *this;
            return tmp -= offset;
        }
        iterator& operator-=(int offset) { return *this += -offset; }
    };
    bool empty() const { return (first == 0 ? 0 : last - first) == 0; }
    iterator begin() { return iterator(first, this); }
    iterator end() { return iterator(last, this); }
};
}

namespace EC {
namespace Cutscene {
namespace Actor {
class ActionPlayAnimation {
public:
    void ResetAppliedGad();
};

class Actor {
public:
    void ResetClipGads();

    char pad0[0x528];
    std::vector<ClipRecord> clipRecords;
};
}
}
}

typedef EC::Cutscene::Actor::ClipRecord Rec;
typedef std::vector<Rec> Vec;

static __forceinline Rec* VBegin(Vec& v)
{
    return !v.empty() ? &*v.begin() : 0;
}

static __forceinline Rec* VEnd(Vec& v)
{
    return !v.empty() ? &*(v.end() - 1) + 1 : 0;
}

// FUNCTION: 0x007D3BC0
void EC::Cutscene::Actor::Actor::ResetClipGads()
{
    for (Rec* it = VBegin(clipRecords); it != VEnd(clipRecords); ++it) {
        ((ActionPlayAnimation*)it->i40)->ResetAppliedGad();
    }
}
