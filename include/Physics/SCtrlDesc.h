#pragma once

namespace Physics
{
struct SCtrlDesc
{
  public:
    virtual ~SCtrlDesc(); // slot 0, 0x0069E260
    virtual /*?*/ void _purecall(
        /* signature not read: see the disassembly */) = 0; /* new slot 1, not yet
                                                               matched, pure */
};
} // namespace Physics
