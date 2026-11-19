namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUIBookback : public GUI::GUIScene {
public:
    virtual void* GetClassInfo();
};
}

extern int DAT_00C3626C;
extern int DAT_00C082F0;
extern int DAT_00C082EC;

// FUNCTION: 0x00717210
void* GUI::GUIBookback::GetClassInfo() {
    if ((DAT_00C3626C & 1) == 0) {
        DAT_00C3626C = DAT_00C3626C | 1;
        DAT_00C082F0 = (int)GUI::GUIScene::GetClassInfo();
    }
    return &DAT_00C082EC;
}
