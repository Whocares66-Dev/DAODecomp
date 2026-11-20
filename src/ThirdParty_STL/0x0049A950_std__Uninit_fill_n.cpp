#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>
class Offer {
public:
    Offer(const Offer& other);
    ~Offer();
    std::wstring unk00, unk1C, unk38;
    int unk54;
    std::wstring unk58, unk74, unk90, unkAC, unkC8, unkE4, unk100, unk11C, unk138, unk154;
    unsigned char unk170, unk171, unk172, unk173;
};
// FUNCTION: 0x0049A950 std::_Uninit_fill_n<Offer*,unsigned int,Offer>
void* force_it = (void*)(void(*)(Offer*, unsigned int, const Offer&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Offer*, unsigned int, Offer>;
