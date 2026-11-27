#include "OC3Ent/Face/FxLinkFn.h"
#include "OC3Ent/Face/FxNegateLinkFn.h"
namespace OC3Ent { namespace Face {
void FxFree(void*, int);
struct FxName;
}}
void __fastcall FUN_00A0CCF0(OC3Ent::Face::FxName** p);

struct NameHolder {
    OC3Ent::Face::FxName* name;
    int pad;
    ~NameHolder() { FUN_00A0CCF0(&name); }
};
struct LinkArray {
    void* data; int size; int count;
    ~LinkArray() {
        OC3Ent::Face::FxFree(data, size);
        data = 0; count = 0; size = 0;
    }
};



// Destructor of FxNegateLinkFn: releases its array and name.
// FUNCTION: 0x00A11170
OC3Ent::Face::FxNegateLinkFn::~FxNegateLinkFn() {}
