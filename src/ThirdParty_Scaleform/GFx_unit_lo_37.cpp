// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontCompactor.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxStream.h"

enum
{
    GFx_CompactedFontBufSize = 4096
};

// Reads size bytes of the stream into data through the buffer buf.
static __forceinline void GFx_ReadCompactedFontData(GPodVector<UByte> &data, GFxStream *in, UInt size, UByte *buf)
{
    data.capacity(size);
    int total = 0;
    do
    {
        int count = (int)(size - total) > GFx_CompactedFontBufSize ? GFx_CompactedFontBufSize : size - total;
        int read = in->ReadToBuffer(buf, count);
        total += read;
        if (read > 0)
        {
            const UByte *pend = buf + GFx_CompactedFontBufSize; // HACK(0x00961A10)
            for (int i = 0; i < read; ++i)
                data.push_back(pend[i - GFx_CompactedFontBufSize]); // HACK(0x00961A10)
        }
        if (read != count)
        {
            in->LogError("Could not read tag DefineCompactedFont. Broken gfx file.\n");
            break;
        }
    } while (total < (int)size);
}

// Reads the DefineCompactedFont payload and copies its metrics into the font.
// FUNCTION: 0x00961A10
void GFxFontDataCompactedGfx::Read(GFxLoadProcess *load, const GFxTagInfo &tag)
{
    GFxStream *in = load->GetStream();
    in->LogParse("reading DefineCompactedFont:\n");

    UInt dataSize = tag.TagLength - 2;
    UByte *buf = (UByte *)GALLOC(GFx_CompactedFontBufSize);
    GFx_ReadCompactedFontData(Container, in, dataSize, buf);

    CompactedFont.AcquireFont(0);
    SetFontMetrics(CompactedFont.GetLeading(), CompactedFont.GetAscent(), CompactedFont.GetDescent());
    in->LogParse("read font \"%s\"\n", GetName());
    Flags = CompactedFont.GetFontFlags();
    if (buf)
        GFREE(buf);
}
