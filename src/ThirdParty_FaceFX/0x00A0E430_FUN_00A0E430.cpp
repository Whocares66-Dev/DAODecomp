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
// FUNCTION: 0x00A0E430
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
