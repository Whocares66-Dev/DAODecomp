namespace Multithreading {
class ScopedLock {
public:
    char unk0;
    void* mutex;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(void* p);
    ~SynchSafePointer();
};
}
class SafePointerNameMap {
public:
    int pad[3];
    void* FindOrDefault(void* name);
};
namespace Graphics {
class MaterialObjectManager {
public:
    int pad0;
    SafePointerNameMap nameMap;
    int pad1[9];
    int mutex;
    Multithreading::SynchSafePointer<int> Find(void* name);
};
}
// FUNCTION: 0x004F7230
Multithreading::SynchSafePointer<int> Graphics::MaterialObjectManager::Find(void* name)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    return Multithreading::SynchSafePointer<int>(nameMap.FindOrDefault(name));
}
