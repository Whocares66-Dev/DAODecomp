// Keep the compiler string typedef separate from the recovered string layout.
#define wstring CompilerWideString
#include <vector>
// Complete cleanup declarations for the recovered pointer-vector
// specialization.
#include "Gff4/Template.h" // verified class header (tools/adopt.py)
#undef wstring
#include "WStringMap.h"
#include <functional>
#include <string.h>
// out of line in the exe
template <> void std::vector<Gff4::Template>::push_back(const Gff4::Template &value);

namespace stdext
{
template <class K, class C> class hash_compare
{
  public:
    hash_compare() : comp()
    {
    }
    C comp;
};
template <class K, class V> class hash_map
{
  public:
    typedef hash_compare<K, std::less<K> > key_compare;
    typedef std::allocator<V> allocator_type;
    __declspec(noinline) hash_map(const key_compare &traits, const allocator_type &al)
    {
        Init();
    }
    void Init();
    ~hash_map();
    int pad[10];
};
} // namespace stdext

namespace Gff4
{

typedef stdext::hash_map<unsigned int, unsigned int> UIntMap;

struct HashWrap
{
    UIntMap h;
    int unk28;
    int unk2c;
    HashWrap() : h(UIntMap::key_compare(), UIntMap::allocator_type()), unk28(0), unk2c(0)
    {
    }
};

class File
{
  public:
    File(unsigned int platform, unsigned int fileType);
    struct
    {
        int m0, m1, m2, m3, m4, m5, m6;
    } head;
    ECBase::ECDynArray<Gff4::Template> templates;
    ECBase::ECDynArray<unsigned char> bytes2c;
    int unk3c;
    HashWrap hashes;
    ECBase::ECDynArray<unsigned char> bytes70;
    WStringMap<void *> names80;
};
} // namespace Gff4

// FUNCTION: 0x00A2C3C0
Gff4::File::File(unsigned int platform, unsigned int fileType)
    : head(), templates(0), bytes2c(0), hashes(), bytes70(0), names80(0)
{
    head.m0 = 0x20464647;
    head.m1 = 0x302e3456;
    head.m3 = platform;
    head.m4 = fileType;
    Gff4::Template value;
    value.unkC = -1;
    templates.push_back(value);
    unk3c = 1;
}
