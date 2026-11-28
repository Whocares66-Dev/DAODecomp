class GFxASCharacter
{
  public:
    unsigned char vfunction9(int, int);
};
class GFxSprite : public GFxASCharacter
{
  public:
    bool vfunction9(int, int);
};
// FUNCTION: 0x00965400
bool GFxSprite::vfunction9(int a, int b)
{
    return GFxASCharacter::vfunction9(a, b);
}
