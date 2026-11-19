// Candidate for 0x005234E0 GUI::ScaleformAtlas::LoadAtlasFile.

namespace std {
template<class T> class vector {
public:
    int pad0[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
class wstring {
public:
    int pad0[7];
    ~wstring();
};
}

namespace GUI {
class ScaleformAtlas {
public:
    int pad0[0x16];
    std::vector<std::wstring> textureNames;
    bool LoadAtlasFile(void* xmlName);
};
}

class ScaleformAtlasReader {
public:
    char pad0[0x4c];
    ScaleformAtlasReader(void* xmlName, void* atlasTable, void* textureNames);
    bool FUN_00442940();
    ~ScaleformAtlasReader();
};

// FUNCTION: 0x005234E0
bool GUI::ScaleformAtlas::LoadAtlasFile(void* xmlName)
{
    ScaleformAtlasReader reader(xmlName, this, &textureNames);
    bool result = reader.FUN_00442940();
    return result;
}
