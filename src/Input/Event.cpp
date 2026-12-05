// The original translation unit of the object 0x0089B990..0x008CED90 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "ECInput/Event.h"
#include "InputMapper.h"
#include "Messages/Message.h"
#include "Renderer/GTextureD3D9Impl.h"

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
