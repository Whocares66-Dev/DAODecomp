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

    LegacyCommand() : context(""), name(0), code(0)
    {
    }
    LegacyCommand(const char *ctx, const char *nm) : context(ctx), name(nm), code(0)
    {
    }
};

} // namespace Fesl
