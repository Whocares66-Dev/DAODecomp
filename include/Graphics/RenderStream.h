#pragma once
#include "General/Token.h"
#include "Graphics/IMemoryFootprint.h"

namespace Graphics
{
class RenderStream : public General::Token, public Graphics::IMemoryFootprint
{
  public:
    struct Triple
    {
        int a, b, c;
        bool flag;
        Triple()
        {
            flag = true;
            c = 0;
            b = 0;
            a = 0;
        }
    };
    int unk4;
    Triple t;
    virtual ~RenderStream(); // slot 0 of the table at +4, 0x008699A0
    virtual void GetMemoryFootprint(int *a, int *b) = 0;
};
#ifndef GRAPHICS_RENDERSTREAM_OUT_OF_LINE
__forceinline RenderStream::~RenderStream()
{
}
class __declspec(novtable) RenderStream;
#endif
} // namespace Graphics
