#include "ResRef.h"  // verified class header (tools/adopt.py)
#include "CSAreaList.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace std { struct Alloc { int unk0; ~Alloc(); }; }
struct VectorConstructionCleanup {
    void* owner;
    __forceinline VectorConstructionCleanup(void* p) { owner = p; _ReadWriteBarrier(); unsigned* fields = static_cast<unsigned*>(p); fields[1] = 0; fields[2] = 0; fields[3] = 0; }
    __forceinline ~VectorConstructionCleanup() { if (owner) reinterpret_cast<std::Alloc*>(static_cast<char*>(owner) + 16)->~Alloc(); }
};
// FUNCTION: 0x006FBD80 std::vector<CSAreaList::Entry>::vector
template<> std::vector<CSAreaList::Entry>::vector(unsigned int n) {
    VectorConstructionCleanup cleanup(this);

    if (0 < n) resize(n, CSAreaList::Entry());
    cleanup.owner = 0;
}




