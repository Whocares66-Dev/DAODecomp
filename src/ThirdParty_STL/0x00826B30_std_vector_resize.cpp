#include <vector>
#include "Physics/ActorUserRecord.h"

namespace Stub {
void __fastcall NoOp(void*);
}

namespace {
struct ResizeValue;
}

inline void* operator new(size_t, ResizeValue&);

namespace {
// The binary calls the folded empty destructor for the temporary fill value.
struct ResizeValue {
    int storage[sizeof(Physics::ActorUserRecord) / sizeof(int)];

    __forceinline explicit ResizeValue(Physics::ActorUserRecord*& value)
    {
        value = new (*this) Physics::ActorUserRecord;
    }

    ~ResizeValue()
    {
        reinterpret_cast<Physics::ActorUserRecord*>(storage)->~ActorUserRecord();
        Stub::NoOp(storage);
    }
};
}

inline void* operator new(size_t, ResizeValue& temporary)
{
    return temporary.storage;
}

// FUNCTION: 0x00826B30 std::vector<Physics::ActorUserRecord>::resize
template <>
inline void std::vector<Physics::ActorUserRecord>::resize(size_type count)
{
    Physics::ActorUserRecord* value;
    ResizeValue temporary(value);
    resize(count, *value);
}

template class std::vector<Physics::ActorUserRecord>;
