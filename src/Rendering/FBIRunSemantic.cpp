#include "Renderer/FBIRunSemantic.h"
#include "Renderer/FrameBufferEffects.h" // verified class header (tools/adopt.py)

namespace Renderer {}

namespace Renderer {
class FBITargetSub {
public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
};
} // namespace Renderer

namespace Renderer {
class FBITarget {
public:
  int pad0[0x15];
  FBITargetSub *sub;
};
} // namespace Renderer

// From src/Rendering/0x0045D850_Renderer_FBIRunSemantic_FBIRunSemantic.cpp
// FUNCTION: 0x0045D850
::Renderer::FBIRunSemantic::FBIRunSemantic(void *filter, void *semantic,
                                           void *target)
    : FrameBufferInstruction(11) {
  if (semantic != 0 && filter != 0) {
    this->filter = filter;
    this->semantic = semantic;
    this->target = target;
    this->unk4 = 1;
  }
}

// From src/Rendering/0x0045D890_Renderer_FBIRunSemantic_Execute.cpp
// FUNCTION: 0x0045D890
void ::Renderer::FBIRunSemantic::Execute() {
  if (this->unk4 != 0) {
    ::Renderer::FrameBufferEffects::DrawFilterQuad(this->filter,
                                                   this->semantic);
    ::Renderer::FBITarget *t = (::Renderer::FBITarget *)this->target;
    if (t != 0) {
      t->sub->Slot6();
    }
  }
}
