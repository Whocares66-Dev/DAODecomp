#pragma once

namespace GUI {
class GUIMap {
public:
    void BeginMaskRender(bool clear);
    void StampBrush(float* brush);
    void EndMaskRender();
};
}

class IGameRenderOperation {
public:
    virtual ~IGameRenderOperation();
    virtual void Execute() = 0;
    virtual void Restore() = 0;
};

class MinimapRenderOperation : public IGameRenderOperation {
public:
    virtual void Execute();  // override slot 1, matched, 0x007C9840
    virtual void Restore();  /* override slot 2, not yet matched, named after MinimapRefreshOperation::Restore */
    unsigned char pending;
    char pad1[0x20 - 0x5];
    GUI::GUIMap* guiMap;
    char pad2[0x30 - 0x24];
};
