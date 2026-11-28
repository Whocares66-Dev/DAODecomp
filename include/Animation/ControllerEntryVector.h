#pragma once

namespace Animation
{
struct ControllerEntry
{
    int data[5];
};
} // namespace Animation

namespace Animation
{
class ControllerEntryVector
{
  public:
    ControllerEntry *Back();
    static ControllerEntry s_default;
    int unk0;               // +0x0 own, 1 files [type?]
    ControllerEntry *first; // +0x4 own, 1 files
    ControllerEntry *last;  // +0x8 own, 1 files
};
} // namespace Animation
