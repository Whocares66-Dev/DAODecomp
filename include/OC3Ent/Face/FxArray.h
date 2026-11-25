#pragma once
// OC3Ent::Face::FxArray<T>: FaceFX's growable array, 12 bytes whatever T is, no virtuals. Proven by the exe:
//   +0 data pointer, +4 capacity (in elements), +8 count: the push_back at 0x00A0E430 (FxArray<4-byte element>)
//   tests count (+8) against capacity (+4), grows to max(1, 2*capacity) elements by FxAlloc (0x00A08AC0), copies the
//   old elements, frees the old block with FxFree(data, capacity * sizeof(T)) (0x00A085C0); the destructor
//   0x00A157E0 frees (data, capacity) and zeroes all three words.
// Instantiations seen in the exe (element stride, from the destroy loops): 1 (the byte arrays inside FxString),
//   4 (pointers, FxName, dwords), 8 (name + float pair), 12 (FxString, 12-byte records), 0x14, 0x20 (FxAnimCurve),
//   0x24 (FxFaceGraphNodeLink), 0x30 (FxBone), 0x54 (FxAnim), 0x20 (FxFaceGraphNodeUserProperty).
namespace OC3Ent {
namespace Face {
template<class T> class FxArray {
public:
    ~FxArray();  // 0x00A157E0 (one instantiation; the others are separate copies)

    T* data;               // +0x0
    unsigned int capacity; // +0x4 elements allocated
    unsigned int count;    // +0x8 elements in use
};
}
}
