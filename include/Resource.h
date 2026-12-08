#pragma once
#include "EC/PureResourceHelper.h"

// Resource: one named resource a resource source (ECResMan::ResourceSource)
// holds. 0x40 bytes: DirectorySource::Add allocates it with `push 0x40` before
// operator new (0x004D02DB) and the constructor 0x004BE890 writes every field
// (offset, fileSize and length start at -1). Fields and evidence: the address
// library's structs.csv rows for Resource. Its own functions
// 0x004BE890..0x004BF060 are one source file (src/Resources/Resource.cpp).
#include "ECBase/ECString.h"
namespace Multithreading { class Task; }

namespace ECResMan
{
class ResourceSource;
class ReadRequest;
} // namespace ECResMan
namespace ECBase
{
class ECString;
}
class Resource;
struct ResourceSlot
{
    Resource *ptr;
    ResourceSlot() throw(); // 0x00451780 (folded Stub::ClearDword_0x0)
};

template <class T> class WStringMap;

class Resource
{
  public:
    Resource();                                               // 0x004BE890
    inline Resource(const Resource &other) : name(other.name) // 0x004CC430
    {
        source = other.source;
        bytes = other.bytes;
        request = other.request;
        offset = other.offset;
        fileSize = other.fileSize;
        length = other.length;
        state = other.state;
        referenceCount = other.referenceCount;
        markedForRemoval = other.markedForRemoval;
        hasReplacementBuffer = other.hasReplacementBuffer;
        borrowed = other.borrowed;
        read = other.read;
    }
    ~Resource();            // 0x004BEAC0
    void AddReference();    // 0x004BE8D0
    ECResMan::ReadRequest *GetReadRequest(); // 0x004BE8E0
    void ReadOnFirstUse();  // 0x004BE950
    void FreeReadRequest(); // 0x004BEA90
    int UpdateLoadState();  // 0x004BEBC0: 0 none, 1 loading, 2 loaded, 3 failed
    // inline, no out-of-line copy (name INFERRED): an unreferenced or
    // still-loading resource may be closed. Its own inline call shapes
    // ResourceSource::Close 0x004E6740 (the same condition written in the caller
    // does not)
    bool CanClose()
    {
        if (referenceCount > 0 && UpdateLoadState() != 1)
            return false;
        return true;
    }
    void StartLoad(int a, Multithreading::Task * b, bool wait); // 0x004BECD0
    bool FreeWhenUnused();                   // 0x004BEDE0
    bool ReplaceBuffer(unsigned int length, unsigned int fileSize,
                       unsigned char *bytes);                  // 0x004BEF40
    void DropReference();                             // 0x004BF010
    void AttachMemory(unsigned char *data, unsigned int size); // 0x004BF030
    void *GetBuffer();                                // 0x004BF060
    void SetName(ECBase::ECString *name);             // 0x004CEB90
    static bool __stdcall ReplaceBufferIfValid(Resource *resource, unsigned int a, unsigned int b,
                                               unsigned int c); // 0x004E6550
    static WStringMap<EC::PureResourceHelper *> s_processors;
    static EC::PureResourceHelper *FindProcessor(ECBase::ECString *extension); // 0x004E6F30 (cdecl)
    static void RegisterProcessor(const ECBase::ECString *extension,
                                  EC::PureResourceHelper *processor); // 0x004E6FC0 (cdecl)

    ECBase::ECString name;            // +0x00
    ECResMan::ResourceSource *source; // +0x1C
    unsigned char *bytes;                      // +0x20
    ECResMan::ReadRequest *request;   // +0x24
    unsigned int offset;              // +0x28: where the bytes begin in the source's file, -1 for none
    unsigned int fileSize;            // +0x2C
    unsigned int length;              // +0x30
    int state;                        // +0x34
    unsigned short referenceCount;    // +0x38: AddReference 0x004BE8D0 `add word [ecx+0x38],1`
    unsigned char markedForRemoval;   // +0x3A
    bool hasReplacementBuffer;        // +0x3B
    bool borrowed;                    // +0x3C: the buffer is not the resource's to free
    bool read;                        // +0x3D: ReadOnFirstUse has run
};

typedef char Resource_size_must_be_0x40[sizeof(Resource) == 0x40 ? 1 : -1];
