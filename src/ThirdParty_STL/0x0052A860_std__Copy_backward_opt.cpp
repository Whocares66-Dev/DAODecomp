#include <algorithm>
struct Ref;
struct RefOps { void (__fastcall *add)(Ref*); void (__fastcall *release)(Ref*, int); };
struct Ref { int unk0, unk4; RefOps* ops; };
struct Smart { Ref* p; __forceinline Smart& operator=(const Smart& o) { if (o.p) o.p->ops->add(o.p); if (p) p->ops->release(p, 0); p = o.p; return *this; } };
struct ResourceHandle { int unk0, unk4; ResourceHandle& operator=(const ResourceHandle&); };
struct Elem20 { Smart p; int unk4; ResourceHandle resource; char unk10; };
// FUNCTION: 0x0052A860 std::_Copy_backward_opt
template Elem20* __cdecl std::_Copy_backward_opt(Elem20*, Elem20*, Elem20*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
