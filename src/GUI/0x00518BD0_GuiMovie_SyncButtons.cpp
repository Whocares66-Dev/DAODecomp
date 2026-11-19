class GuiMovie {
public:
    int pad0[0x34 / 4];
    unsigned int flags34;
    void MouseDown(int button, int* pos, bool doubleClick);
    void MouseUp(int button, int* pos);
    void SyncButtons(bool left, bool middle, bool right, int* pos);
};

// FUNCTION: 0x00518BD0
void GuiMovie::SyncButtons(bool left, bool middle, bool right, int* pos) {
    if (left) {
        if ((flags34 & 0x11) == 0) {
            MouseDown(0, pos, false);
        }
    } else if ((flags34 & 0x11) != 0) {
        MouseUp(0, pos);
    }
    if (middle) {
        if ((flags34 & 0x44) == 0) {
            MouseDown(2, pos, false);
        }
    } else if ((flags34 & 0x44) != 0) {
        MouseUp(2, pos);
    }
    if (right) {
        if ((flags34 & 0x22) == 0) {
            MouseDown(1, pos, false);
            return;
        }
    } else if ((flags34 & 0x22) != 0) {
        MouseUp(1, pos);
    }
}
