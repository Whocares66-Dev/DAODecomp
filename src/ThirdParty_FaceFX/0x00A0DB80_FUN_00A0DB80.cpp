// Returns the 16-bit field at offset +4 of the object in ecx.
// FUNCTION: 0x00A0DB80
unsigned short __fastcall FUN_00A0DB80(const void* self)
{
    return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(self) + 4);
}
