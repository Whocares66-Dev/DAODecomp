#include <new>
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxObject { public: virtual ~FxObject(); FxObject() {} };
}}
// FUNCTION: 0x00A12A50
OC3Ent::Face::FxObject* FUN_00A12A50() {
    OC3Ent::Face::FxObject* p = (OC3Ent::Face::FxObject*)OC3Ent::Face::FxAlloc(4);
    if (p != 0) {
        new (p) OC3Ent::Face::FxObject;
        return p;
    }
    return 0;
}
