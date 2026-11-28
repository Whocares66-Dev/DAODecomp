#ifndef INC_GFxFontLib_H
#define INC_GFxFontLib_H

#include "GFxLoader.h"

class GFxFontResource;
class GFxMovieDef;

class GFxFontLib : public GFxState
{
    class GFxFontLibImpl *pImpl;

  public:
    GFxFontLib();
    virtual ~GFxFontLib();

    void AddFontsFrom(GFxMovieDef *md, bool pin = 1);

    class FontResult
    {
        friend class GFxFontLib;

        GFxMovieDef *pMovieDef;
        GFxFontResource *pFontResource;
        void SetResult(GFxMovieDef *pmovieDef, GFxFontResource *pfont);

      public:
        FontResult()
        {
            pMovieDef = 0;
            pFontResource = 0;
        }
        ~FontResult();

        GFxMovieDef *GetMovieDef() const
        {
            return pMovieDef;
        }
        GFxFontResource *GetFontResource() const
        {
            return pFontResource;
        }
    };

    virtual bool FindFont(FontResult *presult, const char *name, UInt fontFlags, GFxMovieDef *puserDef,
                          GFxSharedState *psharedStates);
};

inline void GFxSharedState::SetFontLib(GFxFontLib *riArg)
{
    SetState(GFxState::State_FontLib, riArg);
}
inline GPtr<GFxFontLib> GFxSharedState::GetFontLib() const
{
    return *(GFxFontLib *)GetStateAddRef(GFxState::State_FontLib);
}

#endif
