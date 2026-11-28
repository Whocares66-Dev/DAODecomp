#pragma once

namespace Renderer
{
class IUmbraRenderer
{
  public:
    virtual ~IUmbraRenderer();
    virtual bool CreateQuery(unsigned int key) = 0;
    virtual void DestroyQuery(unsigned int key) = 0;
    virtual void BeginQuery(unsigned int key) = 0;
    virtual int EndQuery(unsigned int key) = 0;
    virtual bool GetQueryResult(unsigned int key, void *data, bool flush) = 0;
    virtual void BeginBatch() = 0;
    virtual void EndBatch() = 0;
    virtual void DrawQuery(void *query) = 0;
    virtual void SetCamera(void *unused, void *projection, void *eye, void *target, void *up) = 0;
    virtual void DrawLine(void *from, void *to, void *color) = 0;
    virtual void FlushLines() = 0;
};
} // namespace Renderer
