#include "GraphicsStructures/ObjectNodeEmitterSprite.h"
#include "dao_vc8_intrin.h"
#include "Graphics/MaterialSemantic.h" // verified class header (tools/adopt.py)
// Keep the SDK's unused bit-test declarations separate from compiler
// intrinsics.
#define _interlockedbittestandset sdk_bittestandset
#define _interlockedbittestandreset sdk_bittestandreset
#define wstring ManagerWString
#include "Graphics/MaterialObjectManager.h"
#undef wstring
#define MaterialPass TechniqueMaterialPass
#include "Graphics/MaterialTechnique.h"
#undef MaterialPass
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#undef small
#pragma intrinsic(_ReadWriteBarrier)
#include "GraphicsStructures/VertexElement.h"
#include <string.h>

// Keep literal construction in integer-backed storage, as in the original
// caller. The header's wchar_t array otherwise introduces an additional /GS
// buffer cookie.
namespace std
{
template <> basic_string<wchar_t>::basic_string(const wchar_t *);
template <> basic_string<wchar_t>::~basic_string();
} // namespace std
class MaterialName
{
  public:
    __forceinline MaterialName(const wchar_t *text)
    {
        ((std::wstring *)storage)->std::basic_string<wchar_t>::basic_string(text);
    }
    __forceinline ~MaterialName()
    {
        ((std::wstring *)storage)->~basic_string();
    }

  private:
    int storage[sizeof(std::wstring) / sizeof(int)];
};

namespace SmartData
{
class Attribute
{
  public:
    virtual void Release(int flags);
    Graphics::MaterialSemantic *Get();
};
} // namespace SmartData

namespace std
{
template <> vector<unsigned>::vector(const vector<unsigned> &);
template <> void vector<unsigned>::_Tidy() throw();
} // namespace std
class ShaderStreams
{
  public:
    int proxy;
    unsigned *first;
    unsigned *last;
    unsigned *end;
    __forceinline unsigned size() const
    {
        return first == 0 ? 0 : static_cast<unsigned>(last - first);
    }
    __forceinline unsigned &operator[](unsigned i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        unsigned *p = first + i;
        _ReadWriteBarrier();
        return *p;
    }
};
namespace Graphics
{
class MaterialPass : public TechniqueMaterialPass
{
  public:
    bool HasVertexStream(int usage);
};
} // namespace Graphics

namespace GraphicsStructures
{
class SpriteParticle
{
};
} // namespace GraphicsStructures

// FUNCTION: 0x00553C90 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::InitializeDrawBatch
template bool GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::InitializeDrawBatch();
