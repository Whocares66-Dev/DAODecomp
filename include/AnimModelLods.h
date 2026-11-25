#pragma once
// AnimModelLods: AnimBase +0x18. Only the current model's object is read so far.
namespace Graphics { class IBaseObject; }
class AnimModelLods {
public:
    char pad0[4];
    Graphics::IBaseObject* currentModel;   // +0x04: the GraphicsStructures::Object's IBaseObject base (+8)
};
