namespace std {
class wstring {
public:
    int pad[7];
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
    int pad1[(0x70 - 0x38) / 4];
};

class CContent_FMOD : public CContent {
public:
    virtual ~CContent_FMOD();
    void RemoveCallbackAndStop();
    std::wstring first;
    std::wstring second;
    int pad3[1];
    std::wstring third;
};
}

// FUNCTION: 0x005C0500
EclipsePrivate::CContent_FMOD::~CContent_FMOD()
{
    RemoveCallbackAndStop();
}
