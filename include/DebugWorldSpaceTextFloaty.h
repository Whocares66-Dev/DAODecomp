#pragma once
namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int unk0;
    union { wchar_t* pointer; wchar_t buffer[8]; } storage;
    unsigned int size;
    unsigned int capacity;
    const wchar_t* c_str() const { return capacity >= 8 ? storage.pointer : storage.buffer; }
};
}
class Floaty {
public:
    Floaty();
    virtual ~Floaty() throw();
    virtual void Init(bool show, int target, int extra);
    void Init(bool show, void* target, unsigned int extra);
    virtual bool IsKind(int kind) = 0;
    virtual void HasStyle();
    virtual void Update(float dt);
    virtual void SetMessage();
    virtual void SetIcon();
    virtual void OnSignalDamage();
    static void __stdcall QueueCreate(int count);
    void Show();
    void Hide();
    int unk04[4];
    unsigned int unk14;
    unsigned char unk18;
    char pad19[3];
    int unk1C[13];
};
struct DebugWorldSpaceTextFloatyData {
    float unk50, unk54, unk58;
    DebugWorldSpaceTextFloatyData() : unk50(0), unk54(0), unk58(0) {}
};
class DebugWorldSpaceTextFloaty : public Floaty {
public:
    DebugWorldSpaceTextFloaty();
    virtual ~DebugWorldSpaceTextFloaty();
    virtual void Init(bool show, int target, int extra);
    virtual bool IsKind(int kind);
    virtual void Update(float dt);
private:
    DebugWorldSpaceTextFloatyData data;
    int pad1;
    std::wstring text;
};

