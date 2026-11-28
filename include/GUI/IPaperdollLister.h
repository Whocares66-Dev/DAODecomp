#pragma once

namespace GUI
{
class IPaperdollLister
{
  public:
    virtual ~IPaperdollLister(); // slot 0, 0x00734370
    virtual /*?*/ void _purecall(
        /* signature not read: see the disassembly */) = 0; /* new slot 1, not yet
                                                               matched, pure */
};
} // namespace GUI
