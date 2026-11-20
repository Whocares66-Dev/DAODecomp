#include <new>
namespace OC3Ent { namespace Face {
class FxClass {
public:
    bool FUN_00A0DC30(const FxClass* other) const;
};
class FxFaceGraphNode {
public:
    virtual const FxClass* GetClassDesc() const;
};
void* FxAlloc(unsigned bytes);
void FxFree(void* ptr, unsigned bytes);
template<class T> class FxArray {
public:
    T* data;
    unsigned capacity;
    unsigned size;

    __forceinline unsigned Find(T value) const {
        for (unsigned i = 0; i < size; ++i) {
            if (value == data[i]) return i;
        }
        return (unsigned)-1;
    }
    __declspec(noinline) void FUN_00A0E430(T const& value) {
        if (size < capacity) {
            new (data + size) T(value);
            ++size;
            return;
        }
        unsigned newCapacity = capacity ? capacity * 2 : 1;
        T* newData = newCapacity ? static_cast<T*>(FxAlloc(newCapacity * sizeof(T))) : 0;
        unsigned i;
        for (i = 0; i < size; ++i)
            new (newData + i) T(data[i]);
        new (newData + i) T(value);
        T* oldData = data;
        unsigned oldCapacity = capacity;
        data = newData;
        capacity = newCapacity;
        size = i + 1;
        FxFree(oldData, oldCapacity * sizeof(T));
    }
};
struct FUN_00A15760_Entry {
    const FxClass* type;
    FxArray<FxFaceGraphNode*> nodes;
    bool FUN_00A15760(FxFaceGraphNode* node);
};

// Adds a face graph node to the array for its exact class if it is absent.
// FUNCTION: 0x00A15760
bool FUN_00A15760_Entry::FUN_00A15760(FxFaceGraphNode* node) {
    FxFaceGraphNode* saved = node;
    bool added = false;
    const FxClass* expected = type;
    const FxClass* actual = saved->GetClassDesc();
    if (actual && actual->FUN_00A0DC30(expected)) {
        if (nodes.Find(saved) == (unsigned)-1) {
            nodes.FUN_00A0E430(node);
            added = true;
        }
    }
    return added;
}
} }
