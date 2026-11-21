#include <vector>
namespace SaveLoadProxy {
struct SaveEntry {
    int unk0[20];
    SaveEntry();
    SaveEntry(const SaveEntry&);
    ~SaveEntry();
};
}
namespace ECBase {
// The caller uses the engine array's out-of-range default element. This is
// the engine's vector wrapper constructor, rather than vector(count).
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n);
};
template<class T>
ECDynArray<T>::ECDynArray(unsigned int n) {
    if (n > 0)
        this->resize(n, T());
}
}
// FUNCTION: 0x006CE960 ECBase::ECDynArray<SaveLoadProxy::SaveEntry>::ECDynArray
template ECBase::ECDynArray<SaveLoadProxy::SaveEntry>::ECDynArray(unsigned int);
