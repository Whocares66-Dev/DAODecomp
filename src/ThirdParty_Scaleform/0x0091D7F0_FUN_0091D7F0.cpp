struct GRefCountBaseImpl { void AddRef() throw(); };
struct GLock { void Lock() throw(); void Unlock() throw(); };
struct GFxResource : GRefCountBaseImpl { void Release() throw(); };
struct ResEntry {
    GFxResource* res;
    int extra;
    ResEntry() : res(0) {}
    __forceinline const ResEntry& Empty() { res = 0; extra = 0; return *this; }
    ~ResEntry() { if (res) res->Release(); }
    ResEntry& operator=(const ResEntry& other) {
        if (other.res) other.res->AddRef();
        if (res) res->Release();
        res = other.res;
        extra = other.extra;
        return *this;
    }
};
struct FUN_0091D7F0_Object {
    volatile unsigned count;
    ResEntry* entries;
    GLock lock;
    void FUN_0091D7F0(ResEntry* out, unsigned index);
};
// Copies a resource entry under the lock, or an empty entry if the index is out of range.
// FUNCTION: 0x0091D7F0
void FUN_0091D7F0_Object::FUN_0091D7F0(ResEntry* out, unsigned index) {
    lock.Lock();
    *out = index < count ? entries[index] : ResEntry().Empty();
    lock.Unlock();
}




