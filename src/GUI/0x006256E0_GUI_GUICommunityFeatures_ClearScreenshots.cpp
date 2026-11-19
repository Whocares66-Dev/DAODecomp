// Candidate for 0x006256E0 GUI::GUICommunityFeatures::ClearScreenshots.

namespace ECBase {
template<class T>
class ECDynArray {
public:
    void DestroyAll(char freeStorage);
};
}

namespace Stub {
class Holder {
public:
    ECBase::ECDynArray<int>* GetAddress_0xC();
};
}

namespace GUI {
class GUIScreenshotSource {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void RetrieveScreenshotList();
    virtual void vf21(int x);
};

class GUICommunityFeatures {
public:
    int pad0[0x118 / 4];
    GUIScreenshotSource source118;
    int pad1[(0x128 - 0x118 - 4) / 4];
    Stub::Holder holder128;
    int pad2[(0x174 - 0x128 - 4) / 4];
    int field174;
    void ClearScreenshots();
};
}

// FUNCTION: 0x006256E0
void GUI::GUICommunityFeatures::ClearScreenshots()
{
    holder128.GetAddress_0xC()->DestroyAll(0);
    field174 = 0;
    source118.vf21(0);
}
