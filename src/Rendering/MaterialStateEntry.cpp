#include "Graphics/MaterialStateEntry.h"

// FUNCTION: 0x004FA860
Graphics::MaterialStateEntry::~MaterialStateEntry()
{
}

// FUNCTION: 0x004FA650
Graphics::MaterialStateEntry::MaterialStateEntry(const MaterialStateEntry &src)
    : unk0(src.unk0), unk4(src.unk4), unk8(src.unk8), unkC(src.unkC), unk10(src.unk10), unk14(src.unk14),
      unk28(src.unk28)
{
}
