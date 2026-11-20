namespace std {
struct wstring {
    int pad[7];
};
}

namespace stdext {
template<class K, class V>
struct hash_map {
    int pad[3];
    unsigned int count;
    V* operator[](K* key);
    unsigned int erase(K* key);
};
}

class Resource {
public:
    int pad0[0x28 / 4];
    int offset;
    int pad1[(0x30 - 0x2c) / 4];
    unsigned int length;
    void AttachMemory(void* data, unsigned int size);
};

namespace ECResMan {
struct ResourceSource {
    int pad0[8];
    stdext::hash_map<int, Resource*> blockMap;

    bool Lock(bool block);
    bool Unlock();
};

struct RIMSource : ResourceSource {
    int pad1[(0xe8 - 0x30) / 4];
    int unkE8;
    int unkEC;
    int unkF0;
    int pad2[(0x100 - 0xf4) / 4];
    int unk100;
    bool AttachBlock();
};
}

// FUNCTION: 0x004CE8E0
bool ECResMan::RIMSource::AttachBlock()
{
    stdext::hash_map<int, Resource*>& map = blockMap;
    unsigned int count = map.count;
    if (!Lock(false)) {
        return true;
    }
    if (count > 0) {
        int offset = 0;
        do {
            int key = unkF0 + offset;
            Resource* block = *map[&key];
            if (block != 0) {
                block->AttachMemory((void*)((unkE8 - unk100) + block->offset), block->length);
            } else {
                key = unkF0 + offset;
                map.erase(&key);
            }
            offset += 0x1c;
            count = count - 1;
        } while (count != 0);
    }
    Unlock();
    return true;
}

