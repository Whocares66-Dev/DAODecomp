#ifndef INC_GFXCHARACTERDEF_H
#define INC_GFXCHARACTERDEF_H

#include "GRefCount.h"
#include "GTypes2DF.h"
#include "GMatrix2D.h"

#include "GFxResource.h"

#include "GRenderer.h"

class GFxCharacterDef;
class GFxTimelineDef;

class GFxCharacter;
class GFxASCharacter;
class GASExecuteTag;
class GFxDisplayContext;
class GFxPointTestCacheProvider;
class GFxMovieDataDef;
class GFxMovieDefImpl;
class GFxLog;

class GFxCharacterDef : public GFxResource
{
    GFxResourceId Id;

  public:
    enum
    {
        CharId_EmptyMovieClip = GFxResourceId::IdType_InternalConstant | 1,
        CharId_EmptyTextField = GFxResourceId::IdType_InternalConstant | 2,

        CharId_ImageMovieDef_ImageResource = 0,
        CharId_ImageMovieDef_ShapeDef = 1
    };

    GFxCharacterDef() : Id(GFxResourceId(GFxResourceId::InvalidId))
    {
    }

    virtual ~GFxCharacterDef()
    {
    }

    virtual void Display(GFxDisplayContext &context, GFxCharacter *pinstanceInfo);

    virtual bool DefPointTestLocal(const GPointF &ptArg, bool testShapeArg = 0, const GFxCharacter *instArg = 0) const
    {
        GUNUSED3(ptArg, testShapeArg, instArg);
        return false;
    }

    virtual GRectF GetBoundsLocal() const
    {
        return GRectF(0);
    }

    virtual GRectF GetRectBoundsLocal() const
    {
        return GRectF(0);
    }

    virtual UInt GetVersion() const
    {
        GASSERT(0);
        return 0;
    }

    virtual GFxCharacter *CreateCharacterInstance(GFxASCharacter *pparent, GFxResourceId rid,
                                                  GFxMovieDefImpl *pbindingImpl);

    GFxResourceId GetId() const
    {
        return Id;
    }
    void SetId(GFxResourceId idArg)
    {
        Id = idArg;
    }
};

class GFxTimelineDef : public GFxCharacterDef
{
  public:
    struct Frame
    {

        GASExecuteTag **pTagPtrList;
        UInt TagCount;

        Frame() : pTagPtrList(0), TagCount(0)
        {
        }
        Frame(const Frame &srcArg) : pTagPtrList(srcArg.pTagPtrList), TagCount(srcArg.TagCount)
        {
        }

        Frame &operator=(const Frame &srcArg)
        {
            pTagPtrList = srcArg.pTagPtrList;
            TagCount = srcArg.TagCount;
            return *this;
        }

        void DestroyTags();

        UInt GetTagCount() const
        {
            return TagCount;
        }
        GASExecuteTag *GetTag(UInt indexArg) const
        {
            return pTagPtrList[indexArg];
        }
    };

    virtual UInt GetFrameCount() const = 0;

    virtual const Frame GetPlaylist(int frameNumber) const = 0;
    virtual bool GetInitActions(Frame *pframe, int frameNumber) const = 0;

    virtual bool GetLabeledFrame(const char *label, UInt *frameNumber, bool translateNumbers = 1) = 0;
};

class GFxTimelineIODef : public GFxTimelineDef
{
  public:
    virtual void SetLoadingPlaylistFrame(const Frame &frame) = 0;
    virtual void AddFrameName(const char *name, GFxLog *plog) = 0;
};

#endif
