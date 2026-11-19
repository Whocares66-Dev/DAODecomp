class MovieView {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void SetVariable(const char* path, int value, int flag);
};

class GuiMovie {
public:
    int pad0[0x1c / 4];
    MovieView* movieView;
    int pad1[(0x2c - 0x20) / 4];
    int layer;
    void SetFSCommandReturnValue(int value);
};

// FUNCTION: 0x00518830
void GuiMovie::SetFSCommandReturnValue(int value) {
    movieView->SetVariable("_root.fsc_retval", value, 1);
}
