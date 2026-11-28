#pragma once
// GFxFontResource as the game has it: the SDK's class and layout (its
// constructors 0x00960270 / 0x00960330, destructor 0x0095E960, GetKey
// 0x0095EA00 and the deleting destructor 0x00960310 match in
// GFxFontResource_unit.cpp on gfx/GFxFontResource.h). This declaration is for
// the units built on the game's root GFxFont.h (17 vftable slots), which can't
// sit beside gfx/GFxFont.h; the members, their order and the inline bodies are
// the SDK's.
#include "gfx/GRefCount.h"
#include "gfx/GTLTypes.h"
#include "GFxResource.h"
#include "GFxFont.h"
#include "GFxTextureGlyphData.h"

class GFxResourceBinding;

class GFxFontResource : public GFxResource
{
  public:
    GFxFontResource(GFxFont *pfont, GFxResourceBinding *pbinding);

    GFxFontResource(GFxFont *pfont, const GFxResourceKey &key);
    ~GFxFontResource();

    GFxFont *GetFont() const
    {
        return pFont;
    }
    GFxResourceBinding *GetBinding() const
    {
        return pBinding;
    }

    class DisposeHandler
    {
      public:
        virtual ~DisposeHandler()
        {
        }
        virtual void OnDispose(GFxFontResource *) = 0;
    };

    void AddDisposeHandler(DisposeHandler *h);
    void RemoveDisposeHandler(DisposeHandler *h);

    GFxTextureGlyphData *GetTextureGlyphData() const
    {
        return pTGData.GetPtr();
    }

    virtual UInt GetResourceTypeCode() const
    {
        return MakeTypeCode(RT_Font);
    }
    virtual GFxResourceKey GetKey()
    {
        return FontKey;
    }

  private:
    GPtr<GFxFont> pFont;

    GPtr<GFxTextureGlyphData> pTGData;

    GFxResourceBinding *pBinding;

    GFxResourceKey FontKey;

    bool HandlerArrayFlag;
    union {
        DisposeHandler *pHandler;
        GTL::garray<DisposeHandler *> *pHandlerArray;
    };

    SInt16 LowerCaseTop;
    SInt16 UpperCaseTop;
};
