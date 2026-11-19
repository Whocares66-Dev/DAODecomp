struct IDirect3DDevice9;
struct DisplaySettings { int raw[0x12]; };

namespace D3DDriver {

class D3DGraphicsDriver;

class D3DGraphicsDriverManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void FindBestCreationParameters(DisplaySettings* a, DisplaySettings* b, int* mode, void* hwnd, D3DGraphicsDriver* drv, int flag);
};

class D3DGraphicsDriver {
public:
    virtual void Slot0();
    virtual void ToggleFullscreen();
    int pad0[(0x12c - 4) / 4];
    void* parameterCopy;                 // +0x12C
    bool windowed;                       // +0x130
    bool pad131, pad132, pad133;
    int windowedRect[4];                 // +0x134
    int fullscreenRect[4];               // +0x144
    int pad1[(0x164 - 0x154) / 4];
    D3DGraphicsDriverManager* manager;   // +0x164
    void* hwnd;                          // +0x168
};

}

// FUNCTION: 0x00869A90
void D3DDriver::D3DGraphicsDriver::ToggleFullscreen()
{
    windowed = (windowed == false);
    DisplaySettings settings = *(DisplaySettings*)parameterCopy;
    int nowWindowed = (settings.raw[12] == 0);
    int mode[15];
    mode[0] = 1;
    mode[1] = 2;
    mode[2] = 1;
    mode[3] = 0;
    mode[4] = 2;
    settings.raw[12] = nowWindowed;
    mode[6] = 0;
    mode[7] = 2;
    mode[8] = 2;
    mode[9] = 2;
    mode[10] = 2;
    mode[11] = 2;
    mode[12] = 2;
    mode[13] = 0;
    mode[14] = 0;
    int left, top, right, bottom;
    if (nowWindowed != 0) {
        left = windowedRect[0];
        top = windowedRect[1];
        right = windowedRect[2];
        bottom = windowedRect[3];
    } else {
        left = fullscreenRect[0];
        top = fullscreenRect[1];
        right = fullscreenRect[2];
        bottom = fullscreenRect[3];
    }
    int w = right - left;
    int h = bottom - top;
    if (w > 0 && h > 0) {
        mode[5] = 2;
        settings.raw[4] = w;
        settings.raw[5] = h;
    } else {
        mode[5] = 0;
    }
    manager->FindBestCreationParameters(&settings, &settings, mode, hwnd, this, 1);
}
