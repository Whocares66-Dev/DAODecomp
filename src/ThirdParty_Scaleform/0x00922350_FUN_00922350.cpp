struct GFxEditTextCharacter_data { char pad0[0x11c]; int unk11C; };
struct GFxEditTextCharacter { char pad0[0x9c]; GFxEditTextCharacter_data* data; int vfunction94(); };
// FUNCTION: 0x00922350
int GFxEditTextCharacter::vfunction94() { int value = data->unk11C; if (value != 0) return *(int*)(value + 0x58); return -1; }
