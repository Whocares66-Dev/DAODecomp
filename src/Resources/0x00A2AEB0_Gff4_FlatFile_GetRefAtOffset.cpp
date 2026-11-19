namespace ECBase {
template <class K, class V>
struct ECHashMap {
    V* Find(const K& key);
};
}

namespace Gff4 {
struct FlatRef {
    void* Set(unsigned int file, unsigned int index, unsigned int offset);
};

class FlatFile {
public:
    char pad0[0x40];
    void* GetRefAtOffset(void* out, unsigned int offset);
};
}

// FUNCTION: 0x00A2AEB0
void* Gff4::FlatFile::GetRefAtOffset(void* out, unsigned int offset)
{
    ECBase::ECHashMap<unsigned int, unsigned short>* map =
        (ECBase::ECHashMap<unsigned int, unsigned short>*)((char*)this + 0x40);
    unsigned short* puVar1 = map->Find(offset);
    ((Gff4::FlatRef*)out)->Set((unsigned int)this, (unsigned int)*puVar1, offset);
    return out;
}
