#include "GraphicsStructures/ObjectNodeEmitter.h"

// ObjectNodeEmitter::BindToPhysicsShapes 0x005420F0 grows its shapes (+0x4C4) by one with it
// FUNCTION: 0x00541AA0
template<> void ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::ResizeZeroFilled(unsigned int count)
{
    this->resize(count, GraphicsStructures::EmitterAttachmentShape());
}
