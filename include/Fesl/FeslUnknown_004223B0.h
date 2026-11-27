#pragma once

namespace Fesl {

class FeslUnknown_0041F960;

// The response parser at 0x0043C940 initializes a two-word cursor with
// the tag buffer at +0 and a zero index at +4.
struct FeslUnknown_004223B0 {
    bool FUN_004223B0(char* name, int size, int* error); // 0x004223B0

    FeslUnknown_0041F960* owner;
    int index;
};

} // namespace Fesl
