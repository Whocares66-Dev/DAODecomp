#pragma once

namespace Fesl
{

// Byte stream under FeslUnknown_00436AA0. Slot 1 writes the low `size` bytes of a value (0x00436AA0 passes a
// sign-extended 16-bit value and 2, 0x00436AC0 a 32-bit value and 4). Reads copy from data + position and fail
// with -1004 in `error` once position + size would pass `capacity` (0x00436A50, 0x00436AE0, 0x00436B80).
class FeslUnknown_00436A50
{
  public:
    virtual void vf00();
    virtual void Write(__int64 value, int size);          // slot 1
    virtual void WriteBytes(const void *bytes, int size); // slot 2 (0x00436D30 writes the text with it)

    void FUN_00436A50(void *out, unsigned size); // 0x00436A50

    unsigned char *data;     // +0x004
    char reserved008[0x400]; // +0x008
    unsigned capacity;       // +0x408
    int writtenSize;         // +0x40C
    unsigned position;       // +0x410
    int error;               // +0x414
};

// The archive the tag selectors serialize through (FeslUnknown_0041D1B0 slots 1 and 2: 0x0041CD10, 0x0041CD40,
// 0x0041CF20, 0x0041D080). Its methods (0x00436AA0..0x00436E40) work on the stream at +4.
class FeslUnknown_00436AA0
{
  public:
    void FUN_00436AA0(unsigned short value);              // 0x00436AA0
    void FUN_00436AC0(unsigned value);                    // 0x00436AC0
    void ReadUInt16(unsigned short *out);                 // 0x00436AE0
    void FUN_00436B80(unsigned *out);                     // 0x00436B80
    void FUN_00436C50(int *out);                          // 0x00436C50: a 32-bit value stored with a 0x80000000 bias
    void FUN_00436D30(const char *text, unsigned length); // 0x00436D30
    void FUN_00436DE0(char *out, int size);               // 0x00436DE0
    void WriteString(const char *text);                   // 0x00436E40

    int flags;                    // +0x00
    FeslUnknown_00436A50 *stream; // +0x04
};

} // namespace Fesl
