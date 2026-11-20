#include <new>
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxArchiveStoreMemoryNoCopy {
public:
    virtual ~FxArchiveStoreMemoryNoCopy();
    unsigned* data;
    unsigned* end;
    unsigned* capacity;
    unsigned flags;
    FxArchiveStoreMemoryNoCopy(unsigned n, unsigned* p) : data(p), end(p), capacity(0), flags(0) {
        if (n != 0 && (unsigned)p > 0) capacity = (unsigned*)n;
        else { data = 0; end = 0; }
    }
};
}}
// FUNCTION: 0x00A1C490
OC3Ent::Face::FxArchiveStoreMemoryNoCopy* FUN_00A1C490(unsigned size, unsigned* data) {
    OC3Ent::Face::FxArchiveStoreMemoryNoCopy* p = (OC3Ent::Face::FxArchiveStoreMemoryNoCopy*)OC3Ent::Face::FxAlloc(0x14);
    if (p) {
        new (p) OC3Ent::Face::FxArchiveStoreMemoryNoCopy(size, data);
        return p;
    }
    return 0;
}
