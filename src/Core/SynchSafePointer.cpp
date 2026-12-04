#include "Graphics/MaterialPixelShader.h"
#include "Graphics/MaterialState.h"
#include "Graphics/Texture.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "Graphics/MaterialVertexShader.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/SynchSafePointer.h"
#include "Multithreading/SynchSafePointerBodies.h"

// The erased holders that use this symbol share Texture's +4 virtual-base
// adjustment and Remove call (0x00538F30).
#pragma comment(linker, "/alternatename:?Release@?$SynchSafePointer@H@Multithreading@@QAEXXZ="                         \
                        "?Release@?$SynchSafePointer@VTexture@Graphics@@@Multithreading@@QAEXXZ")
// So do their constructor (0x00534A70) and copy assignment (0x004F4710): the shared render targets
// (Renderer::s_sharedTargets) and the colour-curve textures hold such targets.
#pragma comment(linker, "/alternatename:??0?$SynchSafePointer@H@Multithreading@@QAE@PAX@Z="                            \
                        "??0?$SynchSafePointer@VTexture@Graphics@@@Multithreading@@QAE@PAX@Z")
#pragma comment(linker, "/alternatename:??0?$SynchSafePointer@X@Multithreading@@QAE@PAX@Z="                            \
                        "??0?$SynchSafePointer@VTexture@Graphics@@@Multithreading@@QAE@PAX@Z")
#pragma comment(linker, "/alternatename:??4?$SynchSafePointer@H@Multithreading@@QAEAAV01@ABV01@@Z="                    \
                        "??4?$SynchSafePointer@VTexture@Graphics@@@Multithreading@@QAEAAV01@ABV01@@Z")
#pragma comment(linker, "/alternatename:?CopyFrom@?$SynchSafePointer@H@Multithreading@@QAEXABV12@@Z="                  \
                        "?CopyFrom@?$SynchSafePointer@VTexture@Graphics@@@Multithreading@@QAEXABV12@@Z")
#pragma comment(linker, "/alternatename:?CopyFrom@?$SynchSafePointer@X@Multithreading@@QAEXABV12@@Z="                  \
                        "?CopyFrom@?$SynchSafePointer@VTexture@Graphics@@@Multithreading@@QAEXABV12@@Z")

// Targets with the vbptr at +4 use the Remove and const AddHolder entry points.
// FUNCTION: 0x00458420 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::operator=
template <>
Multithreading::SynchSafePointer<GraphicsStructures::Morph> &Multithreading::SynchSafePointer<
    GraphicsStructures::Morph>::operator=(GraphicsStructures::Morph *object)
{
    if (target != object)
    {
        if (target != 0)
        {
            target->Remove((unsigned int)this, weak);
        }
        target = object;
        weak = false;
        if (object != 0)
        {
            static_cast<const GraphicsStructures::Morph *>(object)->AddHolder(this, false);
        }
    }
    return *this;
}

// FUNCTION: 0x004D7310 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::Release
template void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::Release();

// FUNCTION: 0x004D7420 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::SynchSafePointer
template Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::SynchSafePointer(void *);
// The Bink shaders' holders (BinkVideo) are built by the same body (the pixel shaders' instance, which the exe
// folds into this one).
template Multithreading::SynchSafePointer<Graphics::MaterialPixelShader>::SynchSafePointer(void *);
#pragma comment(linker, "/alternatename:??0?$SynchSafePointer@VMaterialShader@Graphics@@@Multithreading@@QAE@PAX@Z="   \
                        "??0?$SynchSafePointer@VMaterialPixelShader@Graphics@@@Multithreading@@QAE@PAX@Z")

// FUNCTION: 0x004D7450 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::operator=
template Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> &Multithreading::SynchSafePointer<
    Graphics::MaterialVertexShader>::operator=(Graphics::MaterialVertexShader *);

// FUNCTION: 0x004D74A0
template <>
Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> &Multithreading::SynchSafePointer<
    Graphics::MaterialVertexShader>::operator=(const SynchSafePointer &other)
{
    if (target != other.target)
    {
        if (target != 0)
        {
            target->RemoveHolder((unsigned int)this, weak);
        }
        target = other.target;
        weak = other.weak;
        if (target != 0)
        {
            target->AddHolder(this, weak);
        }
    }
    return *this;
}

// FUNCTION: 0x004FA0E0 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeWeak
template void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeWeak();

// FUNCTION: 0x004FD430 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeWeak
template void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeWeak();

// FUNCTION: 0x004FD450 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeStrong
template void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeStrong();

// FUNCTION: 0x004FD610 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::CopyFrom
template void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::CopyFrom(
    const Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> &);

// FUNCTION: 0x00534A70 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer
template <> Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer(void *object)
{
    target = static_cast<GraphicsStructures::Morph *>(object);
    weak = false;
    if (target != 0)
    {
        static_cast<const GraphicsStructures::Morph *>(target)->AddHolder(this, false);
    }
}

// FUNCTION: 0x0054EB00 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer
template Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer(
    const Multithreading::SynchSafePointer<GraphicsStructures::Morph> &);

// FUNCTION: 0x00569130
template <> bool Multithreading::SynchSafePointer<int>::operator==(const SynchSafePointer &other) const
{
    return target == other.target;
}

// FUNCTION: 0x00572810 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeStrong
template void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeStrong();

// The +4 vbptr family uses the const AddHolder at 0x004F45B0 and Remove at
// 0x00538C90. The pixel shader uses the +0x30 family like the vertex shader.
namespace Multithreading
{
template <class T> static __forceinline void RegisterStrong(SynchSafePointer<T> *holder, void *object)
{
    holder->target = static_cast<T *>(object);
    holder->weak = false;
    if (holder->target)
        static_cast<const T *>(holder->target)->AddHolder(holder, false);
}

template <class T> static __forceinline void Unregister(SynchSafePointer<T> *holder)
{
    T *target = holder->target;
    if (target)
        target->Remove(reinterpret_cast<unsigned int>(holder), holder->weak);
    holder->target = 0;
}

template <> SynchSafePointer<GraphicsStructures::Mesh>::SynchSafePointer(void *object)
{
    RegisterStrong(this, object);
}

template <> SynchSafePointer<GraphicsStructures::ObjectBlueprint>::SynchSafePointer(void *object)
{
    RegisterStrong(this, object);
}

template <> void SynchSafePointer<GraphicsStructures::Mesh>::Release()
{
    Unregister(this);
}
template <> void SynchSafePointer<GraphicsStructures::ObjectBlueprint>::Release()
{
    Unregister(this);
}
template <> void SynchSafePointer<Graphics::MaterialState>::Release()
{
    Unregister(this);
}
template <> void SynchSafePointer<Graphics::Texture>::Release()
{
    Unregister(this);
}
template void SynchSafePointer<GraphicsStructures::Mesh>::CopyFrom(const SynchSafePointer<GraphicsStructures::Mesh> &);
template void SynchSafePointer<GraphicsStructures::ObjectBlueprint>::CopyFrom(
    const SynchSafePointer<GraphicsStructures::ObjectBlueprint> &);
template void SynchSafePointer<Graphics::MaterialState>::CopyFrom(const SynchSafePointer<Graphics::MaterialState> &);
template void SynchSafePointer<Graphics::Texture>::CopyFrom(const SynchSafePointer<Graphics::Texture> &);
template void SynchSafePointer<Graphics::MaterialPixelShader>::Release();
template void SynchSafePointer<Graphics::MaterialPixelShader>::CopyFrom(
    const SynchSafePointer<Graphics::MaterialPixelShader> &);
} // namespace Multithreading

// The +4 family's constructor under Texture's name (folded into 0x00534A70): the erased holders' alias target.
template Multithreading::SynchSafePointer<Graphics::Texture>::SynchSafePointer(void *);
