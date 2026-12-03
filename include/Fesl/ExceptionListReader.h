#pragma once

namespace Fesl
{

class TxnPacket;

// The response parser at 0x0043C940 initializes a two-word cursor with
// the tag buffer at +0 and a zero index at +4.
struct ExceptionListReader
{
    bool FUN_004223B0(char *name, int size, int *error); // 0x004223B0

    TxnPacket *owner;
    int index;
};

} // namespace Fesl
