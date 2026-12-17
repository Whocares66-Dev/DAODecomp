#pragma once
// Eclipse::PlatformWin32: the Win32 platform layer (Eclipse::IPlatform at +0;
// the main window, the splash screen, the cursor and the message pump).
// Constructor 0x004168F0, destructor 0x004169B0 (the slot 0 entry is
// 0x00416AA0).
#include <windows.h>
#include "Eclipse/IPlatform.h"
#include "WStringMap.h"
#include "ECBase/ECString.h"
struct HINSTANCE__;
struct HICON__;
struct HWND__;

namespace Eclipse
{
class PlatformWin32 : public IPlatform
{
  public:
    PlatformWin32(HINSTANCE__ *hInstance, HICON__ *icon, int nCmdShow); // 0x004168F0
    virtual ~PlatformWin32();                                           // 0x004169B0
    virtual bool IsWindowActive()                                       // 0x004169A0
    {
        return windowActive;
    }
    virtual bool CreateMainWindow();  // 0x00416760
    virtual bool DestroyMainWindow(); // 0x00413A70
    virtual HWND__ *GetMainWindow();
    virtual void CreateSplashScreen();                               // 0x00413EF0
    virtual bool PumpSplashScreenMessages();                         // 0x00413AA0
    virtual void DestroySplashScreen();                              // 0x00413B00
    virtual void SetForegroundWindow();                              // 0x00413DA0
    virtual void ShowMainWindow();                                   // 0x00413DB0
    virtual bool PumpMessages(int *exitCode);                        // 0x004147B0
    virtual void ClipCursorToWindow();                               // 0x00413900
    virtual void UnclipCursor();                                     // 0x004139A0
    virtual void HoldCursor();                                       // 0x00414630
    virtual void ReleaseCursor();                                    // 0x00414700
    virtual void SetCursorByName(const ECBase::ECString &name);      // 0x00415490
    virtual bool GetCursorEdge(int *out);                            // 0x004139C0
    virtual void SetCursorClientPosition(POINT point);               // 0x00414750
    virtual void ApplyPendingDisplayMode();                          // 0x00413CB0
    virtual Rect GetClientRect();                                    // 0x00413DD0
    virtual bool SetPendingDisplayMode(int a, int b, bool windowed); // 0x00413D70
    virtual bool IsSSESupported();                                   // 0x00413E10
    virtual bool InitializePhysics();                                // 0x00413E20
    virtual ECBase::ECString GetExecutableVersion();                 // 0x004142C0

    bool HideMainWindow();                                         // 0x004138F0
    void LoadCursorFile(const ECBase::ECString &name);             // 0x00415740
    void LoadCursors();                                            // 0x004158C0
    HWND__ *MakeWindow(int width, int height);                     // 0x00413B10
    void QueueKeyEvent(unsigned int vk, int lParam, bool isPress); // 0x00414860
    static int __stdcall OnWindowMessage(PlatformWin32 *self, HWND hwnd, UINT msg, WPARAM wParam,
                                         LPARAM lParam); // 0x00414970
    static long __stdcall WindowProc(HWND hwnd, UINT msg, WPARAM wParam,
                                     LPARAM lParam); // 0x00415260

    WNDCLASSEXW wc;                // +0x04
    RECT clipRect;                 // +0x34
    HINSTANCE instanceHandle;      // +0x44
    HWND mainWindow;               // +0x48
    HICON windowIcon;              // +0x4C
    int displayWidth;              // +0x50
    int displayHeight;             // +0x54
    int showCommand;               // +0x58
    bool windowClassRegistered;    // +0x5C
    bool cursorClipped;            // +0x5D
    bool cursorHeld;               // +0x5E
    bool fullscreen;               // +0x5F
    bool displayModePending;       // +0x60
    bool windowActive;             // +0x61
    WStringMap<HICON__ *> cursors; // +0x64
    HICON__ *currentCursor;        // +0x90
    POINT lastMousePosition;       // +0x94
    bool cursorInside;             // +0x9C
};
} // namespace Eclipse
