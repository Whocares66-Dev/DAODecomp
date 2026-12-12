#pragma once

namespace Fesl
{

// A transactor slot and the service command tables use the same three-word key.
// Text commands match by context and name, four-character commands by context and code.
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

    bool Matches(const LegacyCommand &other) const; // 0x00420780
};

} // namespace Fesl
