#include "Graphics/MaterialVertexShader.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/SynchSafePointer.h"
#include "Multithreading/SynchSafePointerBodies.h"

template <>
void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::CopyFrom(
    const Multithreading::SynchSafePointer<GraphicsStructures::Morph> &);

// Targets with the vbptr at +4 use the Remove and const AddHolder entry points.
// FUNCTION: 0x00458420 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::operator=
template <>
Multithreading::SynchSafePointer<GraphicsStructures::Morph> &
Multithreading::SynchSafePointer<GraphicsStructures::Morph>::operator=(
    GraphicsStructures::Morph *object) {
  if (target != object) {
    if (target != 0) {
      target->Remove((unsigned int)this, weak);
    }
    target = object;
    weak = false;
    if (object != 0) {
      static_cast<const GraphicsStructures::Morph *>(object)->AddHolder(this,
                                                                        false);
    }
  }
  return *this;
}

// FUNCTION: 0x004D7310 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::Release
template void
Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::Release();

// FUNCTION: 0x004D7420 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::SynchSafePointer
template Multithreading::SynchSafePointer<
    Graphics::MaterialVertexShader>::SynchSafePointer(void *);

// FUNCTION: 0x004D7450 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::operator=
template Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> &
Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::operator=(
    Graphics::MaterialVertexShader *);

// FUNCTION: 0x004D74A0
template <>
Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> &
Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::operator=(
    const SynchSafePointer &other) {
  if (target != other.target) {
    if (target != 0) {
      target->RemoveHolder((unsigned int)this, weak);
    }
    target = other.target;
    weak = other.weak;
    if (target != 0) {
      target->AddHolder(this, weak);
    }
  }
  return *this;
}

// FUNCTION: 0x004FA0E0 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeWeak
template void
Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeWeak();

// FUNCTION: 0x004FD430 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeWeak
template void
Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeWeak();

// FUNCTION: 0x004FD450 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeStrong
template void
Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeStrong();

// FUNCTION: 0x004FD610 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::CopyFrom
template void
Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::CopyFrom(
    const Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> &);

// FUNCTION: 0x00534A70 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer
template <>
Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer(
    void *object) {
  target = static_cast<GraphicsStructures::Morph *>(object);
  weak = false;
  if (target != 0) {
    static_cast<const GraphicsStructures::Morph *>(target)->AddHolder(this,
                                                                      false);
  }
}

// FUNCTION: 0x0054EB00 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer
template Multithreading::SynchSafePointer<GraphicsStructures::Morph>::
    SynchSafePointer(
        const Multithreading::SynchSafePointer<GraphicsStructures::Morph> &);

// FUNCTION: 0x00569130
template <>
bool Multithreading::SynchSafePointer<int>::operator==(
    const SynchSafePointer &other) const {
  return target == other.target;
}

// FUNCTION: 0x00572810 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeStrong
template void
Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeStrong();
