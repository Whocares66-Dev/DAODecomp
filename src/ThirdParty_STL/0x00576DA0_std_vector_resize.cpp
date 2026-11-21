#include <vector>
class Resources {
public:
    int unk0;
    Resources& operator=(const Resources&);
    void Release();
};
namespace Multithreading {
template<class T> struct SynchSafePointer : T {
    ~SynchSafePointer() { this->Release(); }
    bool operator==(const SynchSafePointer& o) const { return this->unk0 == o.unk0; }
    bool operator<(const SynchSafePointer& o) const { return this->unk0 < o.unk0; }
};
}
// FUNCTION: 0x00576DA0 std::vector<Multithreading::SynchSafePointer<Resources> >::resize
template class std::vector<Multithreading::SynchSafePointer<Resources> >;
