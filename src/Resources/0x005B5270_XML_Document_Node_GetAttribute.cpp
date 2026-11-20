#include <vector>
#include <utility>
namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
    int _raw[7];
};
}
class XML_Document_Node {
public:
    int pad0[0xb];
    std::vector<std::pair<ECBase::ECString, ECBase::ECString> > attributes;
    ECBase::ECString& GetAttribute(const ECBase::ECString& name, ECBase::ECString& defaultValue);
};
// FUNCTION: 0x005B5270
ECBase::ECString& XML_Document_Node::GetAttribute(const ECBase::ECString& name, ECBase::ECString& defaultValue)
{
    for (std::vector<std::pair<ECBase::ECString, ECBase::ECString> >::iterator it = attributes.begin(); it != attributes.end(); ++it) {
        if (it->first == name) return it->second;
    }
    return defaultValue;
}
