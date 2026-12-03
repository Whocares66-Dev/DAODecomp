#ifndef INC_GFXMOVIEDEFKEY_H
#define INC_GFXMOVIEDEFKEY_H

#include "GFxMovieDef.h"

class GFxMovieDataDefFileKeyData : public GRefCountBase<GFxMovieDataDefFileKeyData>
{
    friend class GFxMovieDataDefFileKeyInterface;

    GFxString FileName;
    GPtr<GFxFileOpener> pFileOpener;

    SInt64 ModifyTime;

    GPtr<GFxImageCreator> pImageCreator;

    GPtr<GFxPreprocessParams> pPreprocessParams;

  public:
    GFxMovieDataDefFileKeyData(const char *filenameArg, SInt64 modifyTimeArg, GFxFileOpener *fileOpenerArg,
                               GFxImageCreator *imageCreatorArg, GFxPreprocessParams *preprocessParamsArg)
    {
        SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
        FileName = filenameArg;
        ModifyTime = modifyTimeArg;
        pFileOpener = fileOpenerArg;
        pImageCreator = imageCreatorArg;
        pPreprocessParams = preprocessParamsArg;
    }

    bool operator==(GFxMovieDataDefFileKeyData &otherArg) const
    {
        return pFileOpener == otherArg.pFileOpener && pImageCreator == otherArg.pImageCreator &&
               ModifyTime == otherArg.ModifyTime && FileName == otherArg.FileName &&
               pPreprocessParams == otherArg.pPreprocessParams;
    }
    bool operator!=(GFxMovieDataDefFileKeyData &otherArg) const
    {
        return !operator==(otherArg);
    }

    size_t GetHashCode() const
    {
        size_t fileHashCodeVar = GFxString::BernsteinHashFunction(FileName.ToCStr(), FileName.GetSize());
        return fileHashCodeVar ^ ((size_t)ModifyTime) ^ ((size_t)pFileOpener.GetPtr()) ^
               (((size_t)pFileOpener.GetPtr()) >> 7) ^ ((size_t)pImageCreator.GetPtr()) ^
               (((size_t)pImageCreator.GetPtr()) >> 7) ^ ((size_t)pPreprocessParams.GetPtr()) ^
               (((size_t)pPreprocessParams.GetPtr()) >> 7);
    }
};

class GFxMovieDataDefFileKeyInterface : public GFxResourceKey::KeyInterface
{
  public:
    typedef GFxResourceKey::KeyHandle KeyHandle;

    virtual void AddRef(KeyHandle hdataArg)
    {
        GASSERT(hdataArg);
        ((GFxMovieDataDefFileKeyData *)hdataArg)->AddRef();
    }
    virtual void Release(KeyHandle hdataArg)
    {
        GASSERT(hdataArg);
        ((GFxMovieDataDefFileKeyData *)hdataArg)->Release();
    }

    virtual GFxResourceKey::KeyType GetKeyType(KeyHandle hdataArg) const
    {
        GUNUSED(hdataArg);
        return GFxResourceKey::Key_File;
    }

    virtual size_t GetHashCode(KeyHandle hdataArg) const
    {
        GASSERT(hdataArg);
        return ((GFxMovieDataDefFileKeyData *)hdataArg)->GetHashCode();
    }

    virtual bool KeyEquals(KeyHandle hdataArg, const GFxResourceKey &otherArg)
    {
        if (this != otherArg.GetKeyInterface())
            return 0;
        return *((GFxMovieDataDefFileKeyData *)hdataArg) == *((GFxMovieDataDefFileKeyData *)otherArg.GetKeyData());
    }

    const char *GetFileURL(KeyHandle hdataArg) const
    {
        GFxMovieDataDefFileKeyData *dataVar = (GFxMovieDataDefFileKeyData *)hdataArg;
        GASSERT(dataVar);
        return dataVar->FileName.ToCStr();
    }
};

class GFxMovieDefImplKey : public GRefCountBase<GFxMovieDefImplKey>
{
    GPtr<GFxMovieDataDef> pDataDef;
    GPtr<GFxMovieDefBindStates> pBindStates;

  public:
    GFxMovieDefImplKey(GFxMovieDataDef *dataDefArg, GFxMovieDefBindStates *bindStatesArg)
        : pDataDef(dataDefArg), pBindStates(bindStatesArg)
    {
        SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    }

    size_t GetHashCode() const
    {
        return ((size_t)pDataDef.GetPtr()) ^ (((size_t)pDataDef.GetPtr()) >> 7) ^ pBindStates->GetHashCode();
    }
    bool operator==(GFxMovieDefImplKey &otherArg) const
    {
        return pDataDef == otherArg.pDataDef && *pBindStates == *otherArg.pBindStates;
    }
    bool operator!=(GFxMovieDefImplKey &otherArg) const
    {
        return !operator==(otherArg);
    }
};

class GFxMovieDefImplKeyInterface : public GFxResourceKey::KeyInterface
{
  public:
    typedef GFxResourceKey::KeyHandle KeyHandle;

    virtual void AddRef(KeyHandle hdataArg)
    {
        GASSERT(hdataArg);
        ((GFxMovieDefImplKey *)hdataArg)->AddRef();
    }
    virtual void Release(KeyHandle hdataArg)
    {
        GASSERT(hdataArg);
        ((GFxMovieDefImplKey *)hdataArg)->Release();
    }
    virtual GFxResourceKey::KeyType GetKeyType(KeyHandle hdataArg) const
    {
        GUNUSED(hdataArg);
        return GFxResourceKey::Key_Unique;
    }

    virtual size_t GetHashCode(KeyHandle hdataArg) const
    {
        GASSERT(hdataArg);
        return ((GFxMovieDefImplKey *)hdataArg)->GetHashCode();
    }
    virtual bool KeyEquals(KeyHandle hdataArg, const GFxResourceKey &otherArg)
    {
        if (this != otherArg.GetKeyInterface())
            return 0;
        return *((GFxMovieDefImplKey *)hdataArg) == *((GFxMovieDefImplKey *)otherArg.GetKeyData());
    }
};

#endif
