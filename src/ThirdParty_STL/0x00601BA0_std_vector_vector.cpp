#include <vector>
namespace Gff4 {
struct StructReader {
    int unk0, unk4, unk8, unkC;
    StructReader() : unk0(0), unk4(0), unk8(0), unkC(0) {}
};
}
template<> void std::vector<Gff4::StructReader>::resize(unsigned int, Gff4::StructReader);
template<> void std::vector<Gff4::StructReader>::_Tidy();
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
};
// FUNCTION: 0x00601BA0
template<> ECDynArray<Gff4::StructReader>::ECDynArray(unsigned int count) {
    if (count > 0) resize(count, Gff4::StructReader());
}
}
