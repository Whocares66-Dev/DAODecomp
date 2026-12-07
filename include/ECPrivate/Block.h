#pragma once

namespace ECPrivate
{
// Header of a pool block: the payload follows it and a Footer closes the block.
struct Block
{
    // The 8 bytes closing a block: its size and tag
    struct Footer
    {
        unsigned int size; // +0x0
        unsigned int tag;  // +0x4
    };

    unsigned int size;   // +0x0: total block size, including header and footer
    unsigned char tagA;  // +0x4
    unsigned char tagB;  // +0x5
    unsigned char shift; // +0x6: alignment exponent
    unsigned char flags; // +0x7
    Block *next;         // +0x8: free list link
    Block *prev;         // +0xC: free list link

    // Byte addressing inside the arena
    Block *Plus(unsigned int bytes)
    {
        return static_cast<Block *>(static_cast<void *>(static_cast<char *>(static_cast<void *>(this)) + bytes));
    }
    Block *Minus(unsigned int bytes)
    {
        return static_cast<Block *>(static_cast<void *>(static_cast<char *>(static_cast<void *>(this)) - bytes));
    }
    Footer *PrecedingFooter()
    {
        return static_cast<Footer *>(static_cast<void *>(this)) - 1;
    }
    Footer *EndFooter()
    {
        return Plus(size)->PrecedingFooter();
    }
    unsigned int OffsetTo(const void *p)
    {
        return static_cast<const char *>(p) - static_cast<const char *>(static_cast<const void *>(this));
    }
};
} // namespace ECPrivate
