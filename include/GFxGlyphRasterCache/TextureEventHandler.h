#pragma once

struct ChangeHandlerData
{
    void FUN_009E0030(int value, int event);
};
class GTexture
{
  public:
    class ChangeHandler
    {
      public:
        virtual ~ChangeHandler();
        virtual void vfunction2(int, int);
        virtual bool vf08(int);
    };
};
class GFxGlyphRasterCache
{
  public:
    GFxGlyphRasterCache();
    class TextureEventHandler : public GTexture::ChangeHandler
    {
      public:
        virtual void vfunction2(int unused, int event);
        ChangeHandlerData *ChangeHandler_data;
        int unk8;
        int unk0C;
        int unk10;
    };
};
