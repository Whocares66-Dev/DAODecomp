namespace std {
template<class T> class vector {
public:
    vector(unsigned int);
    ~vector();
    void push_back(const T&);
    int pad[4];
};
}
namespace Gff4 {
class BlockRef {
public:
    void* block;
    unsigned int unk4, offset;
    bool HasField(unsigned int);
    BlockRef GetStructFieldRef(unsigned int);
    unsigned int GetListCount();
    unsigned char GetListElementByte(int);
};
}
class Core {
public:
    template<class T> void VectorReserveIfLarger(unsigned int);
};
class CCArea {
public:
    static std::vector<unsigned char> __stdcall ReadSavedAreaMap(Gff4::BlockRef saved);
};
// FUNCTION: 0x00681F50
std::vector<unsigned char> __stdcall CCArea::ReadSavedAreaMap(Gff4::BlockRef saved)
{
    std::vector<unsigned char> result(0);
    if (saved.block && saved.HasField(0x3e90)) {
        Gff4::BlockRef list = saved.GetStructFieldRef(0x3e90);
        if (list.block) {
            unsigned int size = list.GetListCount();
            ((Core*)&result)->VectorReserveIfLarger<unsigned char>(size);
            for (unsigned int i = 0; i < size; ++i) {
                unsigned char value = list.GetListElementByte(i);
                result.push_back(value);
            }
        }
    }
    return result;
}
