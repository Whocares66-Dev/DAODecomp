#include <string.h>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Graphics/DeviceStatePair.h"
#include "TexManager/TexturePool.h"
#include "GFxMovieView.h"
#include "GuiMovieEntry.h"
#include "GraphicsStructures/ClothAttachment.h"
#include "SmartData/TokenPath.h"
#include "Gff4/ListReader.h"
#include "CCArea.h"
#include "MapTrail.h"
#include "EC/Cutscene/Actor.h"
#include "D3DDriver/ShaderMember.h"
#include "Eclipse/GroupedInputMappings.h"
#include "Math/Vector3.h"
#include "Multithreading/SynchSafePointer.h"
#include "Graphics/Material.h"
#include "EC/Cutscene/Actor/ActionFrameBufferEffect.h"
#include "Resource.h"

// The array members the units that call them declare out of line (body-less `template<>` declarations) and the exe
// emits as one COMDAT per element type. Explicit instantiations of the template's own bodies; where the exe's
// default element differs from what the compiler builds for T() the body is written out.

using namespace ECBase;

// FUNCTION: 0x004CE120 ECBase::ECDynArray<Resource>::ECDynArray
template ECDynArray<Resource>::ECDynArray(unsigned int);

// FUNCTION: 0x004F3B40 ECBase::ECDynArray<Graphics::DeviceStatePair>::ECDynArray
template ECDynArray<Graphics::DeviceStatePair>::ECDynArray(unsigned int);
// the same body, folded
template ECDynArray<TexManager::PoolEntry>::ECDynArray(unsigned int);

// FUNCTION: 0x0052BB30 ECBase::ECDynArray<GuiMovieEntry>::ECDynArray
inline GuiMovieEntry::~GuiMovieEntry()
{
}
template ECDynArray<GuiMovieEntry>::ECDynArray(unsigned int);

// FUNCTION: 0x0058E2D0 ECBase::ECDynArray<GraphicsStructures::ClothAttachment>::ECDynArray
template ECDynArray<GraphicsStructures::ClothAttachment>::ECDynArray(unsigned int);

// FUNCTION: 0x005C79A0 ECBase::ECDynArray<SmartData::TokenPath>::ECDynArray
template ECDynArray<SmartData::TokenPath>::ECDynArray(unsigned int);

// FUNCTION: 0x005E7D10 ECBase::ECDynArray<ECBase::ECDynArray<ECBase::ECString> >::ECDynArray
template ECDynArray<ECDynArray<ECString> >::ECDynArray(unsigned int);

// FUNCTION: 0x00601BA0 ECBase::ECDynArray<Gff4::ListReader>::ECDynArray
// the default element is all zero words
namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<Gff4::ListReader> &v, unsigned int n)
{
    Gff4::ListReader zero(0, 0, 0, 0);
    v.resize(n, zero);
}
} // namespace ECBase
template ECDynArray<Gff4::ListReader>::ECDynArray(unsigned int);

// FUNCTION: 0x006827E0 ECBase::ECDynArray<PooledVfx>::ECDynArray
template ECDynArray<PooledVfx>::ECDynArray(unsigned int);
// the same 12-byte body, folded
template ECDynArray<EC::Cutscene::Actor::ActionFrameBufferEffect::Key>::ECDynArray(unsigned int);

// FUNCTION: 0x007D6E40 ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::ECDynArray
template ECDynArray<EC::Cutscene::Actor::ClipRecord>::ECDynArray(unsigned int);

// FUNCTION: 0x007D7940 ECBase::ECDynArray<EC::Cutscene::Actor::BlendGadRecord>::ECDynArray
template ECDynArray<EC::Cutscene::Actor::BlendGadRecord>::ECDynArray(unsigned int);

// FUNCTION: 0x008488E0 ECBase::ECDynArray<TexManager::TexturePool::Spec>::ECDynArray
// the default element is all zero words
namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<TexManager::TexturePool::Spec> &v, unsigned int n)
{
    TexManager::TexturePool::Spec zero;
    memset(&zero, 0, sizeof zero);
    v.resize(n, zero);
}
} // namespace ECBase
template ECDynArray<TexManager::TexturePool::Spec>::ECDynArray(unsigned int);

// FUNCTION: 0x00872870 ECBase::ECDynArray<D3DDriver::ShaderMember>::ECDynArray
template __declspec(noinline) void std::vector<D3DDriver::ShaderMember>::resize(size_type);
namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<D3DDriver::ShaderMember> &v, unsigned int n)
{
    v.resize(n);
}
} // namespace ECBase
template ECDynArray<D3DDriver::ShaderMember>::ECDynArray(unsigned int);

// FUNCTION: 0x008940D0 ECBase::ECDynArray<Eclipse::GroupedInputMappings::Mapping>::ECDynArray
// the default element is left as the stack has it
namespace ECBase
{
template <>
__forceinline void ECDynArrayResizeDefault(std::vector<Eclipse::GroupedInputMappings::Mapping> &v, unsigned int n)
{
    Eclipse::GroupedInputMappings::Mapping element;
    v.resize(n, element);
}
} // namespace ECBase
template ECDynArray<Eclipse::GroupedInputMappings::Mapping>::ECDynArray(unsigned int);

// FUNCTION: 0x004F7F00 ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Material> >::Clear
template void ECDynArray<Multithreading::SynchSafePointer<Graphics::Material> >::Clear(bool);

// FUNCTION: 0x007C88F0 ECBase::ECDynArray<MapTrail>::Clear
template void ECDynArray<MapTrail>::Clear(bool);

// FUNCTION: 0x007D79C0 ECBase::ECDynArray<EC::Cutscene::Actor::BlendGadRecord>::Clear
template void ECDynArray<EC::Cutscene::Actor::BlendGadRecord>::Clear(bool);

// FUNCTION: 0x00A48130 ECBase::ECDynArray<Vector3>::Clear
template void ECDynArray<Vector3>::Clear(bool);
