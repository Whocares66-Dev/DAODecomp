// Candidate for 0x00624FA0 GUI::GUICommunityFeatures::GetClassInfo.

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class GUICommunityFeatures {
public:
    static void* GetClassInfo();
};
}

extern int DAT_00C34064;
extern int DAT_00BFE33C;
extern int DAT_00BFE338;

// FUNCTION: 0x00624FA0
void* GUI::GUICommunityFeatures::GetClassInfo() {
    if ((DAT_00C34064 & 1) == 0) {
        DAT_00C34064 = DAT_00C34064 | 1;
        DAT_00BFE33C = (int)GUI::GUIScene::GetClassInfo();
    }
    return &DAT_00BFE338;
}
