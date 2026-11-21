namespace OC3Ent { namespace Face {
class FxFaceGraphNode;
void* __cdecl FxAlloc(unsigned);
void __cdecl FxFree(void*, unsigned);
template<class T> struct FxArray {
    T* data;
    unsigned capacity, size;
    void FUN_00A0E430(T const& value);
};
}}
// Appends a value, growing the allocation when necessary.
template<> void OC3Ent::Face::FxArray<OC3Ent::Face::FxFaceGraphNode*>::FUN_00A0E430(FxFaceGraphNode* const& value) {
    if (size >= capacity) {
        struct Storage { FxFaceGraphNode** data; unsigned capacity, size; } temp;
        if (capacity == 0) temp.capacity = 1;
        else {
            temp.capacity = capacity * 2;
            if (!temp.capacity) {
                temp.data = 0;
                goto copyElements;
            }
        }
        temp.data = (FxFaceGraphNode**)OC3Ent::Face::FxAlloc(temp.capacity * 4);
copyElements:
        temp.size = 0;
        for (; temp.size < size; ++temp.size) {
            FxFaceGraphNode** dest = temp.data + temp.size;
            if (dest) *dest = data[temp.size];
        }
        FxFaceGraphNode** dest = temp.data + temp.size;
        if (dest) *dest = value;
        FxFaceGraphNode** old = data;
        data = temp.data;
        unsigned oldCapacity = capacity;
        (volatile unsigned&)capacity = temp.capacity;
        (volatile unsigned&)size = temp.size + 1;
        OC3Ent::Face::FxFree(old, oldCapacity * 4);
    } else {
        FxFaceGraphNode** p = data + size;
        if (p) *p = value;
        ++size;
    }
}


using OC3Ent::Face::FxFaceGraphNode;
typedef OC3Ent::Face::FxArray<FxFaceGraphNode*> NodeArray;

class FxArchive {
public:
    int pad0[10];
    NodeArray* unk28;

    unsigned FUN_00A0E590(FxFaceGraphNode* storedNode, unsigned index);
};

// Finds or appends a node, or stores it at a specified index and fills any gaps with nulls.
// FUNCTION: 0x00A0E590
unsigned FxArchive::FUN_00A0E590(FxFaceGraphNode* storedNode, unsigned index) {
    FxFaceGraphNode* const node = static_cast<FxFaceGraphNode* volatile&>(storedNode);
    unsigned slot = index;
    if (node) {
        if (slot == ~0u) {
            unsigned i = 0;
            unsigned count = unk28->size;
            while (i < count) {
                if (node == unk28->data[i]) goto found;
                ++i;
            }
            goto append;
        found:
            if (i != ~0u) return i;
        append:
            NodeArray* array = static_cast<NodeArray* volatile&>(unk28);
            slot = array->size;
            array->FUN_00A0E430(storedNode);
            return slot;
        }

        if (slot >= unk28->size) {
            unsigned toAppend = slot == 0 ? 1 : slot - unk28->size + 1;
            for (unsigned j = 0; j < toAppend; ++j) {
                storedNode = 0;
                unk28->FUN_00A0E430(storedNode);
            }
        }
        unk28->data[slot] = node;
        return slot;
    }
    return ~0u;
}

