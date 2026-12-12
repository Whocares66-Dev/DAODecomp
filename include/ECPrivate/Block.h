#pragma once
#include <stddef.h>

namespace ECPrivate
{
// Header of a pool block: the payload follows it and a Footer closes the block.
struct Block
{
    // The footer distinguishes the full block size from the number of payload bytes requested.
    struct Footer
    {
        unsigned int size;          // +0x0
        unsigned int requestedSize; // +0x4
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

    void Mark()
    {
        SetFlags(flags | Marked);
    }
    void ClearMark()
    {
        SetFlags(flags & ~Marked);
    }

    static Block *FromPayload(void *payload)
    {
        return static_cast<Block *>(payload) - 1;
    }
    char *Payload()
    {
        return Bytes() + sizeof(*this);
    }
    static unsigned int RoundSize(unsigned int bytes)
    {
        return (bytes + 3) & ~3u;
    }
    static __int64 AlignmentMask(unsigned int shift)
    {
        return static_cast<int>((1u << shift) - 1);
    }
    // Explicit alignment uses the full mask. Reallocation uses the stored shift
    // and narrows the mask to the address width before rounding.
    template <class Mask> static char *AlignAddress(char *address, Mask mask)
    {
        const uintptr_t value = reinterpret_cast<uintptr_t>(address);
        return reinterpret_cast<char *>((value + mask) & ~mask);
    }
    void *AlignedPayload(unsigned int shift)
    {
        char *payload = Payload();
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

    unsigned int AvailableSize()
    {
        const void *aligned = AlignedPayload();
        const Footer *end = EndFooter();
        return OffsetTo(end) - OffsetTo(aligned);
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
    // The boundary can be the start of another block or the end of the arena.
    Footer *FooterBefore(unsigned int boundary)
    {
        return reinterpret_cast<Footer *>(Bytes() + boundary - sizeof(Footer));
    }
    Footer *EndFooter()
    {
        return FooterBefore(size);
    }
    ptrdiff_t OffsetTo(const void *p)
    {
        return static_cast<const char *>(p) - Bytes();
    }
};
} // namespace ECPrivate
