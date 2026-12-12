#pragma once
#include <stddef.h>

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

    enum
    {
        InUse = 1,
        Marked = 2
    };

    void SetFlags(unsigned int value)
    {
        flags = static_cast<unsigned char>(value);
    }

    static Block *FromPayload(void *payload)
    {
        return static_cast<Block *>(payload) - 1;
    }
    void *Payload()
    {
        return this + 1;
    }
    static __int64 AlignmentMask(unsigned int shift)
    {
        return static_cast<int>((1u << shift) - 1);
    }
    // Explicit alignment uses the full mask. Reallocation uses the stored shift
    // and narrows the mask to the address width before rounding.
    template <class Mask> static void *AlignAddress(void *address, Mask mask)
    {
        const uintptr_t value = reinterpret_cast<uintptr_t>(address);
        return reinterpret_cast<void *>((value + mask) & ~mask);
    }
    void *AlignedPayload(unsigned int shift)
    {
        void *payload = Payload();
        return AlignAddress(payload, AlignmentMask(shift));
    }
    void *AlignedPayload()
    {
        const __int64 mask = AlignmentMask(shift);
        const uintptr_t alignmentMask = static_cast<uintptr_t>(mask);
        return AlignAddress(Payload(), alignmentMask);
    }
    unsigned int AlignmentPadding(__int64 mask) const
    {
        const uintptr_t address = reinterpret_cast<uintptr_t>(this);
        return (mask - address - (sizeof(Block) - 1)) & mask;
    }

    // Byte addressing inside the arena
    char *Bytes()
    {
        return reinterpret_cast<char *>(this);
    }
    Block *Plus(unsigned int bytes)
    {
        return reinterpret_cast<Block *>(Bytes() + bytes);
    }
    Block *Minus(unsigned int bytes)
    {
        return reinterpret_cast<Block *>(Bytes() - bytes);
    }
    Footer *PrecedingFooter()
    {
        return reinterpret_cast<Footer *>(this) - 1;
    }
    Footer *EndFooter()
    {
        return Plus(size)->PrecedingFooter();
    }
    unsigned int OffsetTo(const void *p)
    {
        return static_cast<const char *>(p) - Bytes();
    }
};
} // namespace ECPrivate
