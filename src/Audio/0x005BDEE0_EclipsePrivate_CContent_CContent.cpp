// Candidate for 0x005BDEE0 EclipsePrivate::CContent::~CContent. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
class wstring {
public:
    ~wstring();
};
}

namespace EclipsePrivate {
class CContent {
public:
    virtual ~CContent();
    int pad0[3];
    float directOcclusion;
    float reverbOcclusion;
    float panLevel;
    std::wstring eventPath;
};
}

// FUNCTION: 0x005BDEE0
EclipsePrivate::CContent::~CContent()
{
}
