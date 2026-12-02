#pragma once

class IGameRenderOperation
{
  public:
    virtual ~IGameRenderOperation()
    {
    }
    virtual void Execute() = 0;
    virtual void Restore() = 0;
    bool pending;
    IGameRenderOperation() : pending(false)
    {
    }
};
