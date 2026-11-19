namespace ECResMan {
class ResourceSource {
public:
    bool Lock(bool block);
    bool Unlock();
    void AddReference();
private:
    int pad0[0x19];
    int refCount;
};
}

// FUNCTION: 0x004E65B0
void ECResMan::ResourceSource::AddReference() {
    if (Lock(false)) {
        refCount++;
        Unlock();
    }
}
