#pragma once

namespace Fesl
{

// An entry in the 51-element four-character command table initialized at
// 0x004238B0.
struct LegacyCommand
{
    const char *context;
    const char *name;
    unsigned code;
};

} // namespace Fesl
