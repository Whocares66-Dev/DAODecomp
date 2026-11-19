namespace std {
class wstring {
    int pad[7];
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
template<class T> class vector {
    int pad[4];
public:
    vector(unsigned n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
class ECString {
    int pad[1];
public:
    bool operator!=(const ECString& other);
};
}

extern ECBase::ECString g_emptyString;

namespace Graphics {
class MaterialObjectInstance;
class MaterialObjectManager {
public:
    static MaterialObjectManager* Get();
    MaterialObjectInstance* CreateInstance(ECBase::ECString* material);
};
}

namespace Renderer {
class FrameBufferFilter {
public:
    FrameBufferFilter(std::wstring* name, ECBase::ECString* material);
    virtual ~FrameBufferFilter();
private:
    bool enabled4;
    bool enabled5;
    char pad6[2];
    std::wstring name8;
    std::vector<unsigned int> vec24;
    Graphics::MaterialObjectInstance* material34;
};
}

// FUNCTION: 0x00460430
Renderer::FrameBufferFilter::FrameBufferFilter(std::wstring* name, ECBase::ECString* material)
    : vec24(0)
{
    name8 = *name;
    enabled5 = false;
    enabled4 = false;
    material34 = 0;
    if (*material != g_emptyString) {
        Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
        Graphics::MaterialObjectInstance* inst = mgr->CreateInstance(material);
        material34 = inst;
        if (inst != 0) {
            enabled5 = true;
            enabled4 = true;
        }
    } else {
        enabled4 = true;
    }
}
