#include <vector>

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(const T& value = T());
    virtual ~Attribute();
    int unk4;
    int unk8;
    T value;
};
}
typedef SmartData::Attribute<float, SmartData::NoMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification> FloatAttribute;

// These separately compiled members retain the VC8 header's real signatures.
template<> void std::vector<FloatAttribute>::resize(unsigned int, FloatAttribute);
template<> void std::vector<FloatAttribute>::_Tidy();

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
};
// The corresponding int constructor (0x005E3D00) has the same control flow and EH handler.
// Both callers supply this temporary to ECDynArray-valued SmartData attributes.
// FUNCTION: 0x007B76A0
 template<> ECDynArray<FloatAttribute>::ECDynArray(unsigned int count) {
    if (count > 0)
        resize(count, FloatAttribute());
}
}
