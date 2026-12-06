// The original translation unit of the object 0x00880520..0x00880570 (ECInput::Event).

#include "PCH/CorePCH.h"
#include "MapWithDescriptor.h"
#include "LocString.h"
#include "ECInput/Event.h"
#include "InputMapper.h"
#include "Messages/Message.h"
#include "Renderer/GTextureD3D9Impl.h"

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

// Folded in the exe with NxConvexForceFieldShapeDesc::isValid (0x008A4B30).
bool Renderer::GTextureD3D9Impl::IsDataValid() const
{
    return d3dTexture ? true : false;
}

// FUNCTION: 0x00AD3F50 `dynamic initializer for 'DAT_00c3b514''
// FUNCTION: 0x00AD8DB0 `dynamic atexit destructor for 'DAT_00c3b514''
MapWithDescriptor DAT_00c3b514((LocString()));
// FUNCTION: 0x00AD3F80 `dynamic initializer for 'DAT_00c3b54c''
// FUNCTION: 0x00AD8DC0 `dynamic atexit destructor for 'DAT_00c3b54c''
MapWithDescriptor DAT_00c3b54c((LocString()));
// FUNCTION: 0x00AD3FB0 `dynamic initializer for 'DAT_00c3b584''
// FUNCTION: 0x00AD8DD0 `dynamic atexit destructor for 'DAT_00c3b584''
MapWithDescriptor DAT_00c3b584((LocString()));
// FUNCTION: 0x00AD3FE0 `dynamic initializer for 'DAT_00c3b5bc''
// FUNCTION: 0x00AD8DE0 `dynamic atexit destructor for 'DAT_00c3b5bc''
MapWithDescriptor DAT_00c3b5bc((LocString()));
