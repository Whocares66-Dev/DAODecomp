class GLock { public: void Lock(); void Unlock(); };
struct HashObject { int pad[4]; int value; };
struct HashNode { int next; int key; HashObject* object; };
struct HashEntries { int unk0; int mask; HashNode nodes[1]; };
struct HashTable { HashEntries* entries; int Find(const int*, int); };
class GFxSharedState { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual HashObject* f3(int); };
class GFxSharedStateImpl {
public:
    int pad[3];
    GFxSharedStateImpl* parent;
    HashTable table;
    GLock lock;
    HashObject* FUN_00915680(int key);
};
// Looks up a shared state, retaining it, or delegates to its parent.
// FUNCTION: 0x00915680
HashObject* GFxSharedStateImpl::FUN_00915680(int key) {
    lock.Lock();
    HashEntries* entries = table.entries;
    int savedKey = *(volatile int*)&key;
    if (entries) {
        int index = table.Find(&key, entries->mask & savedKey);
        if (index >= 0) {
            HashObject** node = &entries->nodes[index].object;
            if (node) {
                HashObject* object = *node;
                void (**vtable)() = *(void (***)())((char*)object + 8);
                ((void (__thiscall *)(HashObject*))vtable[0])(object);
                object = *node;
                lock.Unlock();
                return object;
            }
        }
    }
    lock.Unlock();
    if (parent) {
        return ((GFxSharedState*)((char*)parent + 16))->f3(savedKey);
    }
    return 0;
}



