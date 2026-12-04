// The original translation unit of the object 0x0089B990..0x008CED90 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ECInput/Event.h"
#include "InputMapper.h"
#include "Messages/Message.h"
#include "Renderer/GTextureD3D9Impl.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/LockedRect.h"
#include "Graphics/Texture2D.h"
#include "Graphics/TextureInternal.h"
#include <string.h>
#include "Renderer/ScaleformRenderer.h"
#include "SmartData/Attribute.h"
#include "TexManager/TextureManager.h"

void __cdecl SoftwareResample(void *dst, int dstWidth, int dstHeight, int dstPitch, void *src, int srcWidth,
                              int srcHeight, int srcPitch, int bytesPerPixel);

namespace Renderer
{
void __cdecl MipDownsample2xA8(int *width, int *height, unsigned char *pixels);

}

namespace
{
typedef SmartData::Attribute<void *> TextureAttribute;

__forceinline void RemoveTextureNode(GRendererNode *node)
{
    reinterpret_cast<GRendererNode *>(node->pPrev)->pNext = node->pNext;
    node->pNext->pPrev = node->pPrev;
    node->pPrev = 0;
    node->pNext = 0;
}

} // namespace

// Defined here, away from its callers in InputMapper.cpp, which only declare it.
// NONMATCHING: 5 bytes differ; the unwind-state store of the filler element is scheduled before the word store, the exe stores it after
// FUNCTION: 0x0087C840
template <> ECBase::ECDynArray<InputMapper::Entry>::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        this->resize(count);
    }
}

// FUNCTION: 0x00880520
ECInput::Event::Event(unsigned int *word, unsigned int *state, unsigned int timestamp, unsigned int sequence)
    : key(word, state)
{
    this->timestamp = timestamp;
    this->sequence = sequence;
}

// FUNCTION: 0x00880550
InputMapper::KeyWord ECInput::Event::GetKeyWord() const
{
    return key;
}

// The folded body of the four-dword clear (Stub::ZeroDwords_0_4_8_C).
// FUNCTION: 0x008A30B0
ECInput::Event::Event() : timestamp(0), sequence(0)
{
}

// Defined here (away from InputMapper.cpp's noinline std::vector<Messages::Message *>::_Tidy)
// so it matches the folded ECBase::ECDynArray<PRCDownloadingContent*>::DeleteAll (0x004AC7F0) byte-for-byte.
template <> inline __declspec(noinline) void ECBase::ECDynArray<Messages::Message *>::DeleteAll(bool freeStorage)
{
    unsigned int count = this->size();
    for (unsigned int i = 0; i < count; ++i)
    {
        delete ElementAt(i);
    }
    if (freeStorage)
    {
        this->clear();
        std::vector<Messages::Message *>().swap(*this);
    }
    else
    {
        this->resize(0, 0);
    }
}

void EmitMessageArrayDeleteAll(ECBase::ECDynArray<Messages::Message *> *arr, bool freeStorage)
{
    arr->DeleteAll(freeStorage);
}

// FUNCTION: 0x008A4B30
bool Renderer::GTextureD3D9Impl::IsDataValid() const
{
    return d3dTexture ? true : false;
}
