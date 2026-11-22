#pragma once

namespace std { struct wstring {}; }

class Floaty {
public:
    Floaty();
    virtual ~Floaty() {}
    virtual void Init(bool announce, void* obj, unsigned int id);
    virtual bool IsKind(int kind) = 0;
    virtual void HasStyle();
    virtual void Update();
    virtual void SetMessage();
    virtual void SetIcon(const std::wstring* name);
    virtual void OnSignalDamage();
    static void __stdcall QueueCreate(int count);
    char pad04[0x10];
};

class IconFloaty : public Floaty {
public:
    IconFloaty();
    virtual void Init(bool announce, void* obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual void SetIcon(const std::wstring* name);
    int unk14;
};
