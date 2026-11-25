#include "ECBase/ECString.h"
// Candidate for 0x007220F0 GUI::GUIScreenshots::Close.



class ECResMan {
public:
    class ResMan {
    public:
        void ReleaseSource();
    };
    static ResMan* __stdcall Manager(const ECBase::ECString& name);
};

#include "GUI/GUIScene.h"
namespace GUI {


class GUIScreenshots : public GUIScene {
public:
    void SaveChangedDescriptions();
    void ClearLists();
    void Close();
};

}

// FUNCTION: 0x007220F0
void GUI::GUIScreenshots::Close()
{
    SaveChangedDescriptions();
    ClearLists();
    GUIScene::Close();
    ECResMan::Manager(L"SCREENSHOTS:")->ReleaseSource();
}
