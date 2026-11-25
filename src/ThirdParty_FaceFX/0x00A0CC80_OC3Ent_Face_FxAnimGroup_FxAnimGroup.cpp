#include "OC3Ent/Face/FxObject.h"
#include "OC3Ent/Face/FxNamedObject.h"
namespace OC3Ent { namespace Face {
template<class T> class FxArray { public: T* data; unsigned size, capacity; FxArray() : data(0), size(0), capacity(0) {} ~FxArray(); };
class FxAnimGroup : public FxNamedObject { public: FxArray<int> unk8; virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); FxAnimGroup(); };
}}
// FUNCTION: 0x00A0CC80
OC3Ent::Face::FxAnimGroup::FxAnimGroup() { try {} catch (...) { throw; } }
