#ifndef INC_GFXDLIST_H
#define INC_GFXDLIST_H

#include "GTLTypes.h"
#include "GFxCharacter.h"
#include "GRenderer.h"

#include "GFxMovieDef.h"

class GFxCharPosInfo;
class GFxDisplayList;

class GFxDisplayList : public GNewOverrideBase
{

  private:
    friend class GFxSprite;

    class DisplayEntry
    {
      public:
        enum FrameFlags
        {

            Flag_JustLoaded = 0x00000001,

            Flag_MarkedForRemove = 0x00000002,
        };

        UInt32 Flags;

        GPtr<GFxCharacter> pCharacter;

        DisplayEntry()
        {
            Flags = Flag_JustLoaded;
        }

        DisplayEntry(const DisplayEntry &diArg)
        {
            *this = diArg;
        }

        ~DisplayEntry()
        {
        }

        void operator=(const DisplayEntry &diArg)
        {
            Flags = diArg.Flags;
            pCharacter = diArg.pCharacter;
        }

        void SetCharacter(GFxCharacter *chArg)
        {
            pCharacter = chArg;
        }

        GINLINE int GetDepth() const
        {
            return pCharacter->GetDepth();
        }

        GINLINE bool IsJustLoaded() const
        {
            return (Flags & Flag_JustLoaded) != 0;
        }
        GINLINE bool IsMarkedForRemove() const
        {
            return (Flags & Flag_MarkedForRemove) != 0;
        }

        GINLINE bool CanAdvanceChar() const
        {
            return !(Flags & (Flag_JustLoaded | Flag_MarkedForRemove));
        }

        GINLINE void MarkForRemove(bool remove)
        {
            if (remove)
                Flags |= Flag_MarkedForRemove;
            else
                Flags &= ~Flag_MarkedForRemove;
        }
        GINLINE void ClearJustLoaded()
        {
            Flags &= ~Flag_JustLoaded;
        }

        static int Compare(const void *A, const void *B);
    };

    GTL::garray<DisplayEntry> DisplayObjectArray;

  public:
    void AddDisplayObject(const GFxCharPosInfo &pos, GFxCharacter *ch, bool replaceIfDepthIsOccupied);

    void MoveDisplayObject(const GFxCharPosInfo &pos);

    void ReplaceDisplayObject(const GFxCharPosInfo &pos, GFxCharacter *ch);

    void RemoveDisplayObject(SInt depth, GFxResourceId id);

    void Clear();

    void MarkAllEntriesForRemoval();

    void RemoveMarkedObjects();

    void RemoveEntryAtIndex(UInt index);

    void AdvanceFrame(bool nextFrame, Float framePos);

    void Display(GFxDisplayContext &context, StackData stackData);

    void PropagateMouseEvent(const GFxEventId &id);

    void PropagateKeyEvent(const GFxEventId &id, int *pkeyMask);

    int FindDisplayIndex(int depth);

    int GetDisplayIndex(int depth);

    bool SwapDepths(int depth1, int depth2);

    int GetLargestDepthInUse() const;

    int GetCharacterCount() const
    {
        return (UInt)DisplayObjectArray.size();
    }
    GFxCharacter *GetCharacter(int indexArg) const
    {
        return DisplayObjectArray[indexArg].pCharacter.GetPtr();
    }

    DisplayEntry &GetDisplayObject(UInt idxArg)
    {
        return DisplayObjectArray[idxArg];
    }

    GFxCharacter *GetCharacterAtDepth(int depth);

    GFxASCharacter *GetCharacterByName(GASStringContext *psc, const GASString &name);

    void VisitMembers(GASObjectInterface::MemberVisitor *pvisitor, UInt visitFlags) const;
};

#endif
