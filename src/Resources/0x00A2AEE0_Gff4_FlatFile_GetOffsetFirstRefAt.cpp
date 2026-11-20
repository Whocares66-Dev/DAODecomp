namespace ECBase {
template <class K, class V>
struct ECHashMap {
    V* Find(const K& key);
};
}

namespace Gff4 {
class FlatFile {
public:
    char pad0[0x40];
    void* GetOffsetFirstRefAt(void* __restrict out, unsigned int offset);
};
}

// FUNCTION: 0x00A2AEE0
void* Gff4::FlatFile::GetOffsetFirstRefAt(void* __restrict out, unsigned int offset)
{
    unsigned int k = *(volatile unsigned int*)&offset;
    ECBase::ECHashMap<unsigned int, unsigned short>* map =
        (ECBase::ECHashMap<unsigned int, unsigned short>*)((char*)this + 0x40);
    offset = k;
    unsigned short* p = map->Find(offset);
    unsigned int value = *p;
    ((unsigned int*)out)[1] = k;
    ((void**)out)[0] = this;
    ((unsigned int*)out)[2] = value;
    return out;
}

