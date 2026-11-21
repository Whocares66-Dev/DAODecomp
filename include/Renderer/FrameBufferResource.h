#pragma once
namespace std {
struct wstring {
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    char data[0x1c];
};
}
namespace Renderer {
struct ClearColor { int r, g, b, a; };
class FrameBufferResource {
public:
    FrameBufferResource(const std::wstring& name, int kind);
    virtual void SetAttribute(int a) = 0;
    virtual void IsValid(int a) = 0;
    virtual void OnEvent(int a);
    virtual ~FrameBufferResource();
    virtual void BlendFrom(int a);
    ClearColor GetClearColor() const;
    bool IsValid();
    int kind;
    int exposeMode;
    std::wstring name;
    union { bool dirty; bool unk28; };
    bool exposed;
    bool animatable;
    char pad2B[0x35];
    ClearColor clearColor;
};
}
