#pragma once

class IGameRenderOperation {
public:
    IGameRenderOperation() : pending(false) {}
    virtual ~IGameRenderOperation();
    virtual void Execute() = 0;
    virtual void Restore() = 0;
    bool pending;
};
