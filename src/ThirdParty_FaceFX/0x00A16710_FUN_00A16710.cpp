#include <stddef.h>
void FUN_00A15960(int, int);
struct Container;
void __fastcall FUN_00A163A0(Container*);
struct FxArrOwner { ~FxArrOwner(); };
namespace OC3Ent { class Face { public:
 static void FxFree(void*, unsigned);
 class FxObject { public: virtual ~FxObject(); };
 class FxFaceGraph;
}; }
struct Array4 { void* data; unsigned capacity, count; ~Array4() { OC3Ent::Face::FxFree(data, capacity * 4); data=0; count=0; capacity=0; } };
struct Array16 { char* data; unsigned capacity, count; ~Array16() { FUN_00A15960((int)data, (int)(data + count*16)); OC3Ent::Face::FxFree(data, capacity*16); data=0; count=0; capacity=0; } };
class OC3Ent::Face::FxFaceGraph : public OC3Ent::Face::FxObject { public: Array4 a; FxArrOwner* owner; Array16 b; ~FxFaceGraph(); };
// Clears the graph and releases its owned arrays and state.
// FUNCTION: 0x00A16710
OC3Ent::Face::FxFaceGraph::~FxFaceGraph() { FUN_00A163A0((Container*)this); if (owner) { delete owner; owner=0; } }
