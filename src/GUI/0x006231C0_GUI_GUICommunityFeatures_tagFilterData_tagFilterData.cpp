namespace SmartData {
template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
};

class SmartObject {
public:
    int pad[0x58 / 4];
    ~SmartObject();
};
}

namespace GUI {
namespace GUICommunityFeatures {
class tagFilterData : public SmartData::SmartObject {
public:
    SmartData::Attribute<int, int, int, int> attr58;
    ~tagFilterData();
};
}
}

// FUNCTION: 0x006231C0
GUI::GUICommunityFeatures::tagFilterData::~tagFilterData()
{
}
