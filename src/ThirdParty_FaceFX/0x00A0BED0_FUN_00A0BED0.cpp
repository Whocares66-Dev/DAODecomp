#include <new>
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned);
void __cdecl FxFree(void*, unsigned);
} }
struct Element { int data[12]; };
template<class T> __forceinline void construct(T* dest, const T& source) { new (dest) T(source); }
template<class T> __forceinline void swapValues(T& a, T& b) { T t = a; a = b; b = t; }
struct Storage {
    Element* data;
    unsigned capacity, size;
    __forceinline Storage(unsigned oldCapacity) {
        if (!oldCapacity) capacity = 1;
        else {
            capacity = oldCapacity * 2;
            if (!capacity) { data = 0; size = 0; return; }
        }
        data = (Element*)OC3Ent::Face::FxAlloc(capacity * sizeof(Element));
        size = 0;
    }
    __forceinline ~Storage() { OC3Ent::Face::FxFree(data, capacity * sizeof(Element)); }
    __forceinline void Swap(Storage& other) {
        swapValues(data, other.data);
        swapValues(capacity, other.capacity);
        swapValues(size, other.size);
    }
    void FUN_00A0BED0(const Element& item);
};
// Appends a 48-byte element, growing the backing array when needed.
// FUNCTION: 0x00A0BED0
void Storage::FUN_00A0BED0(const Element& item) {
    if (size >= capacity) {
        Storage temp(capacity);
        for (; temp.size < size; ++temp.size) {
            construct(temp.data + temp.size, data[temp.size]);
        }
        new (temp.data + temp.size) Element(item);
        ++temp.size;
        Swap(temp);
    } else {
        new (data + size) Element(item);
        ++size;
    }
}
