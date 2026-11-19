// Candidate for 0x00627370 GUI::GUICommunityFeatures::Close.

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
class GUIScene {
public:
    void Close();
};

class GUICommunityFeatures : public GUIScene {
public:
    char pad0[0x154];
    Stub::Holder holder154;
    void SaveChangedScreenshotInfo();
    void ClearScreenshots();
    void Close();
};
}

// FUNCTION: 0x00627370
void GUI::GUICommunityFeatures::Close()
{
    SaveChangedScreenshotInfo();
    ClearScreenshots();
    GUIScene::Close();
    holder154.GetAddress_0xC()->DestroyAll(0);
}
