// Candidate for 0x00717BA0 GameModeGUI::SetFinished.

// Stand-in for SmartData::Attribute<bool>: slot 21 (+0x54) is the setter.
class SceneAttr {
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
    virtual void vf20();
    virtual void SetValue(bool value);
};

class GameModeGUI {
public:
    int pad0[0x84 / 4];
    SceneAttr closeSceneCompletely;
    void SetFinished();
};

// FUNCTION: 0x00717BA0
void GameModeGUI::SetFinished()
{
    closeSceneCompletely.SetValue(true);
}
