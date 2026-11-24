namespace NXU {
class NxuPhysicsCollection {
public:
    ~NxuPhysicsCollection();
};
void __cdecl releaseCollection(NxuPhysicsCollection* collection);
}

namespace ECMemory {
}

// FUNCTION: 0x008B59C0 NXU::releaseCollection
void __cdecl NXU::releaseCollection(NXU::NxuPhysicsCollection* collection)
{
    if (collection != 0) {
        collection->~NxuPhysicsCollection();
        ::operator delete(collection);
    }
}
