namespace ECResMan {
class ResourceSource {
public:
    int GetReferenceCount();
    bool Lock(bool block);
    void Unlock();
private:
    int pad0[0x19];
    int referenceCount;   // +0x64
};
}

// FUNCTION: 0x004E6600
int ECResMan::ResourceSource::GetReferenceCount() {
    int count = 0;
    if (Lock(false)) {
        count = referenceCount;
        Unlock();
    }
    return count;
}
