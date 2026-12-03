// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPathDataStorage.h"
template <> UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadUInt32fixlen(UInt) const;
#include "gfx/GFxFontCompactor.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxEvent.h"

// Reads a string and its associated records from paged data.
// From src/ThirdParty_Scaleform/0x00961180_FUN_00961180.cpp
// FUNCTION: 0x00961180
template <> UInt GFxCompactedFont<GPodBVector<UByte, 12> >::AcquireFont(UInt startPos)
{
    if (Decoder.Data->size() < startPos + 15)
        return 0;

    UInt nameLen = 0;
    while ((*Decoder.Data)[startPos + nameLen])
        ++nameLen;
    Name.allocate(nameLen + 1);
    for (UInt i = 0; i < Name.size(); ++i)
        Name[i] = (*Decoder.Data)[startPos + i];

    UInt pos = startPos + Name.size();
    Flags = Decoder.ReadUInt16fixlen(pos);
    pos += 2;
    NominalSize = Decoder.ReadUInt16fixlen(pos);
    pos += 2;
    Ascent = Float(Decoder.ReadSInt16fixlen(pos));
    pos += 2;
    Descent = Float(Decoder.ReadSInt16fixlen(pos));
    pos += 2;
    Leading = Float(Decoder.ReadSInt16fixlen(pos));
    pos += 2;
    UInt count = Decoder.ReadUInt32fixlen(pos);
    NumGlyphs = count;
    pos += 4;
    pos += Decoder.ReadUInt32fixlen(pos) + 4;
    GlyphTableOffset = pos;
    pos += count * 8;
    pos += Decoder.ReadUInt30(pos, &NumKerningPairs);
    KerningTablePos = pos;
    return pos + NumKerningPairs * 6 - startPos;
}

struct GFxHolder;
struct EventKey;
struct GFxASCharacter_0097E030
{
    bool FUN_0097E030(GFxHolder *, const EventKey *);
};

// Executes the event associated with the supplied key.
// From src/ThirdParty_Scaleform/0x0097E340_FUN_0097E340.cpp
// FUNCTION: 0x0097E340
bool GFxASCharacter::ExecuteEvent(const GFxEventId &id)
{
    GPtr<GFxASCharacter> self = this;
    GASEnvironment *penv = GetASEnvironment();
    GPtr<GFxASCharacter> target = penv->GetTarget();

    if (id.Id == GFxEventId::Event_KeyDown || id.Id == GFxEventId::Event_KeyUp)
    {
        GFxMovieRoot *proot = penv->GetMovieRoot();
        if (proot)
            proot->pKeyboardState->UpdateListeners(id.KeyCode, id.AsciiCode, id.WcharCode);
    }

    int result = 0;
    GASValue val;
    if (HasEventHandler(id) && !id.RollOverCnt)
    {
        reinterpret_cast<GFxASCharacter_0097E030 *>(this)->FUN_0097E030(reinterpret_cast<GFxHolder *>(penv),
                                                                        reinterpret_cast<const EventKey *>(&id));
        result = 1;
    }

    GASString funcName = id.GetFunctionName(penv->GetSC());
    if (funcName.GetSize() > 0 && GetMemberRaw(penv->GetSC(), funcName, &val) && !val.IsNull())
    {
        if (penv->CheckExtensions())
        {
            UInt nargs = 0;
            bool ok = true;
            if (id.RollOverCnt)
            {
                GASFunctionRef fn = val.ToFunction(penv);
                if (!fn.IsNull() && fn->GetNumArgs() < 2)
                    ok = false;
            }
            if (ok)
            {
                ++result;
                if (penv->IsVerboseAction())
                    penv->LogAction("\n!!! ExecuteEvent started '%s' = %p\n", funcName.ToCStr(),
                                    val.ToFunction(penv).GetObjectPtr());
                if (id.Id == GFxEventId::Event_RollOver || id.Id == GFxEventId::Event_RollOut ||
                    id.Id == GFxEventId::Event_DragOver || id.Id == GFxEventId::Event_DragOut)
                {
                    penv->Push(GASValue(int(id.RollOverCnt)));
                    nargs = 1;
                }
                if (SInt8(id.MouseIndex) >= 0 || nargs > 0)
                {
                    penv->Push(GASValue(int(SInt8(id.MouseIndex))));
                    ++nargs;
                }
                GAS_Invoke(val, 0, this, penv, nargs, penv->GetTopIndex(), funcName.ToCStr());
                if (nargs > 0)
                    penv->Drop(nargs);
                if (penv->IsVerboseAction())
                    penv->LogAction("!!! ExecuteEvent finished '%s' = %p\n\n", funcName.ToCStr(),
                                    val.ToFunction(penv).GetObjectPtr());
            }
        }
        else if (!id.RollOverCnt)
        {
            ++result;
            if (penv->IsVerboseAction())
                penv->LogAction("\n!!! ExecuteEvent started '%s' = %p\n", funcName.ToCStr(),
                                val.ToFunction(penv).GetObjectPtr());
            GAS_Invoke0(val, 0, this, penv);
            if (penv->IsVerboseAction())
                penv->LogAction("!!! ExecuteEvent finished '%s' = %p\n\n", funcName.ToCStr(),
                                val.ToFunction(penv).GetObjectPtr());
        }
    }
    return result != 0;
}
