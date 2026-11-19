namespace XMLParser2 {
class XMLAttributes {
public:
    int pad0[0x60 / 4];
    ~XMLAttributes();
};
}

namespace Online {
class XMLAttributesPair {
public:
    int pad0[2];
    XMLParser2::XMLAttributes first;
    XMLParser2::XMLAttributes second;
    ~XMLAttributesPair();
};
}

// FUNCTION: 0x00484AE0
Online::XMLAttributesPair::~XMLAttributesPair()
{
}
