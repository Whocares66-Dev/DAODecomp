// Candidate for 0x006C5EC0 GameModeLoading::NotifyGuiLoadStarted.

class GuiSystem {
public:
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24() = 0;
    virtual void vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual void vf28() = 0;
    virtual void vf29() = 0;
    virtual void vf30() = 0;
    virtual void vf31() = 0;
    virtual void vf32() = 0;
    virtual void vf33() = 0;
    virtual void vf34() = 0;
    virtual void vf35() = 0;
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void vf38() = 0;
    virtual void vf39() = 0;
    virtual void vf40() = 0;
    virtual void vf41() = 0;
    virtual void vf42() = 0;
    virtual void vf43() = 0;
    virtual void vf44() = 0;
    virtual void vf45() = 0;
    virtual void vf46() = 0;
    virtual void vf47() = 0;
    virtual void vf48() = 0;
    virtual void vf49() = 0;
    virtual void vf50() = 0;
    virtual void vf51() = 0;
    virtual void vf52() = 0;
    virtual void vf53() = 0;
    virtual void vf54() = 0;
    virtual void vf55() = 0;
    virtual void vf56() = 0;
    virtual void vf57() = 0;
    virtual void vf58() = 0;
    virtual void vf59() = 0;
    virtual void vf60() = 0;
    virtual void vf61() = 0;
    virtual void vf62() = 0;
    virtual void vf63() = 0;
    virtual void vf64() = 0;
    virtual void vf65() = 0;
    virtual void vf66() = 0;
    virtual void vf67() = 0;
    virtual void vf68() = 0;
    virtual void vf69() = 0;
    virtual void vf70() = 0;
    virtual void vf71() = 0;
    virtual void vf72() = 0;
    virtual void vf73() = 0;
    virtual void vf74() = 0;
    virtual void NotifyLoadStarted() = 0;
};

class CClientExoApp {
public:
    int pad0[0x158 / 4];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class GameModeLoading {
public:
    void NotifyGuiLoadStarted();
};

// FUNCTION: 0x006C5EC0
void GameModeLoading::NotifyGuiLoadStarted()
{
    g_clientExoApp->guiSystem->NotifyLoadStarted();
}
