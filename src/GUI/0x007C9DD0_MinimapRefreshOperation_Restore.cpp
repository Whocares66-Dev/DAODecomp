// Candidate for 0x007C9DD0 MinimapRefreshOperation::Restore.

class ExploredAreaMap {
public:
    void RequestMaskRepaint();
};

class IGameRenderOperation {
public:
    virtual ~IGameRenderOperation();
    virtual void Execute() = 0;
    virtual void Restore() = 0;
};

class MinimapRenderOperation : public IGameRenderOperation {
public:
    virtual void Execute();
    virtual void Restore();
    unsigned char pending;
    char pad1[0x20 - 0x5];
    void* guiMap;
    char pad2[0x30 - 0x24];
};

class MinimapRefreshOperation : public MinimapRenderOperation {
public:
    virtual void Execute();
    virtual void Restore();
    float brushScale;
    ExploredAreaMap* exploredMap;
};

// FUNCTION: 0x007C9DD0
void MinimapRefreshOperation::Restore()
{
    if (exploredMap != 0) {
        exploredMap->RequestMaskRepaint();
        return;
    }
}
