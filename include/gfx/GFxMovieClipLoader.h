#ifndef INC_GFXMOVIECLIPLOADER_H
#define INC_GFXMOVIECLIPLOADER_H

#include "GFxAction.h"
#include "GFxString.h"
#include "GFxStringHash.h"
#include "GFxCharacter.h"
#include "GFxObjectProto.h"

class GASMovieClipLoader;
class GASMovieClipLoaderProto;
class GASMovieClipLoaderCtorFunction;

class GASArrayObject;
class GASEnvironment;

class GASMovieClipLoader : public GASObject
{
    friend class GASMovieClipLoaderProto;

    struct ProgressDesc
    {
        int LoadedBytes;
        int TotalBytes;

        ProgressDesc()
        {
        }
        ProgressDesc(int loadedBytesArg, int totalBytesArg) : LoadedBytes(loadedBytesArg), TotalBytes(totalBytesArg)
        {
        }
    };
    GFxStringHash<ProgressDesc> ProgressInfo;
    void commonInit(GASEnvironment *penv);

  public:
    GASMovieClipLoader(GASStringContext *scArg = 0) : GASObject()
    {
        GUNUSED(scArg);
    }
    GASMovieClipLoader(GASStringContext *psc, GASObject *pprototype) : GASObject()
    {
        Set__proto__(psc, pprototype);
    }
    GASMovieClipLoader(GASEnvironment *penv); // 0x009BBCD0

    ObjectType GetObjectType() const
    {
        return Object_MovieClipLoader;
    }

    virtual void NotifyOnLoadStart(GASEnvironment *penv, GFxASCharacter *ptarget);
    virtual void NotifyOnLoadComplete(GASEnvironment *penv, GFxASCharacter *ptarget, int status);
    virtual void NotifyOnLoadInit(GASEnvironment *penv, GFxASCharacter *ptarget);
    virtual void NotifyOnLoadError(GASEnvironment *penv, GFxASCharacter *ptarget, const char *errorCode, int status);
    virtual void NotifyOnLoadProgress(GASEnvironment *penv, GFxASCharacter *ptarget, int loadedBytes, int totalBytes);

    int GetLoadedBytes(GFxASCharacter *pch) const;
    int GetTotalBytes(GFxASCharacter *pch) const;
};

class GASMovieClipLoaderProto : public GASPrototype<GASMovieClipLoader>
{
  public:
    GASMovieClipLoaderProto(GASStringContext *psc, GASObject *pprototype, const GASFunctionRef &constructor);

    static void GetProgress(const GASFnCall &fn);
    static void LoadClip(const GASFnCall &fn);
    static void UnloadClip(const GASFnCall &fn);
};

class GASMovieClipLoaderCtorFunction : public GASCFunctionObject
{
  public:
    virtual GASObject *CreateNewObject(GASEnvironment *penv) const; // slot 12, 0x009BBFD0
    static GASFunctionRef Register(GASGlobalContext *gc);           // 0x009BC050
    GASMovieClipLoaderCtorFunction(GASStringContext *psc);

    static void GlobalCtor(const GASFnCall &fn);
};

#endif
