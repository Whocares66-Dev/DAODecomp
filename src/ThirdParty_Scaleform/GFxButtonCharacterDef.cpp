// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GTLTypes.h"
#include "gfx/GFxButton.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxButtonCharacter.h"
#include "gfx/GFxMovieDef.h"

// FUNCTION: 0x009106D0 GFxButtonCharacterDef::GetBoundsLocal

// FUNCTION: 0x0096EE80 std::garray_base<GFxButtonRecord>::reserve

// FUNCTION: 0x0096F930 std::garray<GFxButtonAction>::resize_impl

// FUNCTION: 0x0096FAC0
void GFxButtonCharacterDef::Read(GFxLoadProcess* p, GFxTagType tagType)
{
    if (tagType == GFxTag_ButtonCharacter)
    {
        for (;;)
        {
            GFxButtonRecord r;
            if (r.Read(p, tagType) == false)
                break;
            UInt i = 0;
            while (i < ButtonRecords.size() && ButtonRecords[i].ButtonLayer <= r.ButtonLayer)
                i++;
            ButtonRecords.insert(i, r);
        }

        ButtonActions.resize(ButtonActions.size() + 1);
        ButtonActions.back().Read(p->GetStream(), tagType);
    }
    else if (tagType == GFxTag_ButtonSound)
    {
        Sound = new GFxButtonSoundDef;
        p->LogParse("button sound options:\n");
        for (int i = 0; i < 4; i++)
        {
            GFxButtonSoundInfo& bs = Sound->ButtonSounds[i];
            bs.SoundId = p->ReadU16();
            if (bs.SoundId > 0)
            {
                p->LogParse("\n    SoundId = %d\n", bs.SoundId);
                bs.SoundStyle.Read(p->GetStream());
            }
        }
    }
    else if (tagType == GFxTag_ButtonCharacter2)
    {
        UByte flags = p->ReadU8();
        Menu = (flags != 0);

        int actionOffset = p->ReadU16();
        int nextActionPos = p->Tell() + actionOffset - 2;

        for (;;)
        {
            GFxButtonRecord r;
            if (r.Read(p, tagType) == false)
                break;
            UInt i = 0;
            while (i < ButtonRecords.size() && ButtonRecords[i].ButtonLayer <= r.ButtonLayer)
                i++;
            ButtonRecords.insert(i, r);
        }

        if (actionOffset > 0)
        {
            p->SetPosition(nextActionPos);

            for (;;)
            {
                int nextActionOffset = p->ReadU16();
                nextActionPos = p->Tell() + nextActionOffset - 2;

                ButtonActions.resize(ButtonActions.size() + 1);
                ButtonActions.back().Read(p->GetStream(), tagType);

                if (nextActionOffset == 0 || p->Tell() >= p->GetTagEndPosition())
                    break;

                p->SetPosition(nextActionPos);
            }
        }
    }
}

// Emits GFxButtonCharacterDef::GetResourceTypeCode (returns MakeTypeCode(RT_ButtonDef) = 0x8100, GFxResource slot 2).
#pragma inline_depth(0)
UInt ForceEmit_GFxButtonCharacterDef_GetResourceTypeCode(const GFxButtonCharacterDef* def)
{
    return def->GFxButtonCharacterDef::GetResourceTypeCode();
}
#pragma inline_depth()

// FUNCTION: 0x00971E90
GFxCharacter* GFxButtonCharacterDef::CreateCharacterInstance(GFxASCharacter* parent, GFxResourceId id,
                                                             GFxMovieDefImpl* binding)
{
    return new GFxButtonCharacter(this, binding, parent, id);
}

// FUNCTION: 0x00972210
GFxButtonCharacterDef::GFxButtonCharacterDef()
    : Sound(0), pScale9Grid(0)
{

}

// FUNCTION: 0x00972250 GFxButtonCharacterDef::GetResourceTypeCode

// FUNCTION: 0x00972260
GFxButtonCharacterDef::~GFxButtonCharacterDef()
{
    delete Sound;
    delete pScale9Grid;
}

// FUNCTION: 0x009724B0 GFxButtonCharacterDef::`scalar deleting destructor'
