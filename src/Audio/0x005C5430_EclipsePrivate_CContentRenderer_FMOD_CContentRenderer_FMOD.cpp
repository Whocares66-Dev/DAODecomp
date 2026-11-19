#include <windows.h>

namespace std {
struct wstring {
    int unk0[7];
    ~wstring();
};
}

namespace EclipsePrivate {
class CContentRenderer {
public:
    virtual ~CContentRenderer();
};

class CContentRenderer_FMOD : public CContentRenderer {
public:
    virtual ~CContentRenderer_FMOD();
    void Shutdown();
private:
    int pad40[0x11];
    std::wstring names[3];
};
}

// FUNCTION: 0x005C5430
EclipsePrivate::CContentRenderer_FMOD::~CContentRenderer_FMOD()
{
    Shutdown();
}
