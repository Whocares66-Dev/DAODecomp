#include <stddef.h>
namespace OC3Ent { namespace Face {
void* FxAlloc(unsigned int);
class FxFaceGraphNodeUserProperty {
    int pad[8];
public:
    void* operator new(size_t n) { return FxAlloc(n); }
    void operator delete(void*);
    FxFaceGraphNodeUserProperty(int);
};
}}
// Allocates and constructs a user property with default flags.
// FUNCTION: 0x00A13C70
OC3Ent::Face::FxFaceGraphNodeUserProperty* fun_00A13C70() {
    return new OC3Ent::Face::FxFaceGraphNodeUserProperty(0);
}

