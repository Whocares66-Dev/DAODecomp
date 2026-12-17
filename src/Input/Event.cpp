// The original translation unit of the object 0x00880520..0x00880570 (ECInput::Event).

#include "PCH/CorePCH.h"
#include "KeyTexts.h"
#include "ECInput/Event.h"
#include "Renderer/GTextureD3D9Impl.h"

// KeyTexts.h: this unit's copies of the four key text maps
// FUNCTION: 0x00AD3F50 `dynamic initializer for 'g_keyboardKeyTexts''
// FUNCTION: 0x00AD3F80 `dynamic initializer for 'g_mouseKeyTexts''
// FUNCTION: 0x00AD3FB0 `dynamic initializer for 'g_axisTexts''
// FUNCTION: 0x00AD3FE0 `dynamic initializer for 'g_triggerTexts''
// FUNCTION: 0x00AD8DB0 `dynamic atexit destructor for 'g_keyboardKeyTexts''
// FUNCTION: 0x00AD8DC0 `dynamic atexit destructor for 'g_mouseKeyTexts''
// FUNCTION: 0x00AD8DD0 `dynamic atexit destructor for 'g_axisTexts''
// FUNCTION: 0x00AD8DE0 `dynamic atexit destructor for 'g_triggerTexts''

// FUNCTION: 0x00880520
ECInput::Event::Event(InputWord *word, InputWord *state, unsigned int timestamp, unsigned int sequence)
    : key(*word, *state)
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

// Folded in the exe with NxConvexForceFieldShapeDesc::isValid (0x008A4B30).
bool Renderer::GTextureD3D9Impl::IsDataValid() const
{
    return d3dTexture ? true : false;
}
