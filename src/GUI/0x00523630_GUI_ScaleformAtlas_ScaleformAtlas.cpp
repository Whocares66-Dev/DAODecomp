namespace std {
template<class T> class vector {
public:
    int pad0[4];
    void _Tidy();
    ~vector() { _Tidy(); }
};
class wstring {
public:
    int pad0[7];
    ~wstring();
};
}

class StringMapStub {
public:
    int pad0[0x16];
    ~StringMapStub();
};

namespace GUI {
class ScaleformAtlas {
public:
    StringMapStub entries;
    std::vector<std::wstring> textureNames;
    ~ScaleformAtlas();
};
}

// FUNCTION: 0x00523630
GUI::ScaleformAtlas::~ScaleformAtlas()
{
}
