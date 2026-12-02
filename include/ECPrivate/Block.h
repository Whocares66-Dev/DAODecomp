#pragma once

namespace ECPrivate
{
class Block
{
  public:
    // The 8 bytes closing a block: its size and tag
    struct Footer
    {
        unsigned int size; // +0x0
        unsigned int tag;  // +0x4
    };
    void *GetFooter(void *block);
    unsigned int GetFooterTag(void *block);
    bool TryMerge(void *a, void *b);
    void SetFooter(void *block, unsigned int size, unsigned int tag);

    unsigned int size;   // +0x0: total block size, including header and footer
    unsigned char tagA;  // +0x4
    unsigned char tagB;  // +0x5
    unsigned char shift; // +0x6: alignment exponent
    unsigned char flags; // +0x7
};
} // namespace ECPrivate
