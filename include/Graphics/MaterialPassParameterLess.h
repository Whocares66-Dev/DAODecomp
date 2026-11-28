#pragma once
// Graphics::MaterialPassParameterLess: the ordering predicate the material pass
// sorts its parameters with (a function object with one bool member: operator()
// 0x005039C0 reads `this` as a pointer to the stage flag, `cmp cl,[ecx]`, and
// with it set tests each parameter's +8 (the stage's slot) instead of +0xC).
// Orders parameters that are bound before those that are not, then by the kind
// virtual slot 0x18, then by an index word (+0x12 or +0x18, picked by the same
// flag), then by address. No virtual functions; one byte of state, instances
// are stack temporaries, so no allocation proves the size; no size assert.
namespace Graphics
{
class MaterialParam;

class MaterialPassParameterLess
{
  public:
    bool operator()(MaterialParam *a,
                    MaterialParam *b) const; // 0x005039C0, ret 8

    bool stage; // +0x00: which of the two slots (+8 or +0xC) decides whether a
                // parameter is bound
};
} // namespace Graphics
