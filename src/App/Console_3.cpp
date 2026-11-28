namespace Stub
{
class Stub
{
  public:
    unsigned GetDword_0x848();
};
} // namespace Stub

namespace Console
{
class Holder
{
  public:
    int unk0;
    Stub::Stub *unk4;
    int pad0[(0x80c - 8) / 4];
    unsigned unk80C;
    Stub::Stub *GetFont()
    {
        return unk4;
    }
    unsigned GetHeight()
    {
        return unk80C;
    }
};

class Console
{
  public:
    int pad0[0x78 / 4];
    Holder *unk78;
    void GetLineScreenPosition(int *outX, int *outY, int mode, int index, float x);
};
} // namespace Console

// From src/App/0x00840C20_Console_Console_GetLineScreenPosition.cpp
// FUNCTION: 0x00840C20
void Console::Console::GetLineScreenPosition(int *outX, int *outY, int mode, int index, float x)
{
    float left = x + 5.0;
    float y = 0.0f;
    switch (mode)
    {
    case 0:
        y = (float)unk78->GetFont()->GetDword_0x848() * index;
        break;
    case 1:
        y = (float)unk78->GetHeight() - (float)unk78->GetFont()->GetDword_0x848() * (index + 1);
        break;
    }
    *outX = (unsigned)left;
    *outY = (unsigned)y;
}
