#include "Resource.h"

// The copy constructor, out of line beside std::vector<Resource>'s members (its caller _Insert_n 0x004CD7FA).
// FUNCTION: 0x004CC430
Resource::Resource(const Resource& other)
    : name(other.name) {
    source = other.source;
    bytes = other.bytes;
    request = other.request;
    offset = other.offset;
    fileSize = other.fileSize;
    length = other.length;
    state = other.state;
    referenceCount = other.referenceCount;
    unk3A = other.unk3A;
    unk3B = other.unk3B;
    borrowed = other.borrowed;
    read = other.read;
}
