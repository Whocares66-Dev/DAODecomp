// Candidate for 0x008455E0 TexManager::DDSResourceHelper::FreeResource.

namespace Multithreading {
template <class T>
struct SynchSafePointer {
    void Release();
};
}

namespace ECMemory {
void operator_delete(void* p);
}

namespace TexManager {
struct DDSResourceHelper {
    void FreeResource(void* holder, unsigned a, unsigned b);
};
}

// FUNCTION: 0x008455E0
void TexManager::DDSResourceHelper::FreeResource(void* holder, unsigned a, unsigned b) {
    if (holder != 0) {
        reinterpret_cast<Multithreading::SynchSafePointer<int>*>(holder)->Release();
        ECMemory::operator_delete(holder);
    }
}
