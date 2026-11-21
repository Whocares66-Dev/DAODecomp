#include <vector>
class Resources {
public:
    Resources();
    Resources(const Resources&);
    void Release();
    ~Resources() { Release(); }
    int unk0;
};
class TlkFile;
class CTlkTable {
public:
    struct TlkEntry {
        TlkFile* file;
        Resources resource;
        int unk8;
    };
};
namespace std {
template<> void vector<CTlkTable::TlkEntry>::resize(unsigned int, CTlkTable::TlkEntry);
template<> void vector<CTlkTable::TlkEntry>::_Tidy();
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
};
}
// A derived count constructor is tested because the original constructs an empty
// vector base before conditionally resizing; the supplied std constructor does not.
// FUNCTION: 0x004E5670
ECBase::ECDynArray<CTlkTable::TlkEntry>::ECDynArray(unsigned int count) {
    if (count > 0) resize(count, CTlkTable::TlkEntry());
}

