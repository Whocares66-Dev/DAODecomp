namespace NXU {
class NxuPhysicsCollection {
public:
    ~NxuPhysicsCollection();
};
void __cdecl releaseCollection(NxuPhysicsCollection* collection);
}

namespace ECMemory {
    void operator_delete(void* p);
}

// FUNCTION: 0x008B59C0 NXU::releaseCollection
void __cdecl NXU::releaseCollection(NXU::NxuPhysicsCollection* collection)
{
    if (collection != 0) {
        collection->~NxuPhysicsCollection();
        ECMemory::operator_delete(collection);
    }
}
