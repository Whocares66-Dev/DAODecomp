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
                               GFxImageCreator *imageCreatorArg, GFxPreprocessParams *preprocessParamsArg);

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
        const size_t nameHash = GFxString::HashFunctor()(FileName);
        const UPInt stateHash =
            UPInt(pFileOpener.GetPtr()) ^ UPInt(pImageCreator.GetPtr()) ^ UPInt(pPreprocessParams.GetPtr());
        return nameHash ^ size_t(ModifyTime) ^ stateHash ^ (stateHash >> 7);
    }
};

class GFxMovieDataDefFileKeyInterface : public GFxResourceKey::KeyInterface
{
    static GFxMovieDataDefFileKeyData &GetKeyData(GFxResourceKey::KeyHandle handle)
    {
        GASSERT(handle);
        return *static_cast<GFxMovieDataDefFileKeyData *>(handle);
    }

  public:
    typedef GFxResourceKey::KeyHandle KeyHandle;

    virtual void AddRef(KeyHandle hdataArg)
    {
        GetKeyData(hdataArg).AddRef();
    }
    virtual void Release(KeyHandle hdataArg)
    {
        GetKeyData(hdataArg).Release();
    }

    virtual GFxResourceKey::KeyType GetKeyType(KeyHandle hdataArg) const
    {
        GUNUSED(hdataArg);
        return GFxResourceKey::Key_File;
    }

    virtual size_t GetHashCode(KeyHandle hdataArg) const
    {
        return GetKeyData(hdataArg).GetHashCode();
    }

    virtual bool KeyEquals(KeyHandle hdataArg, const GFxResourceKey &otherArg)
    {
        if (this != otherArg.GetKeyInterface())
            return false;
        return GetKeyData(hdataArg) == GetKeyData(otherArg.GetKeyData());
    }

    const char *GetFileURL(KeyHandle hdataArg) const
    {
        return GetKeyData(hdataArg).FileName.ToCStr();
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

    size_t GetHashCode() const;
    bool operator==(GFxMovieDefImplKey &otherArg) const;
    bool operator!=(GFxMovieDefImplKey &otherArg) const
    {
        return !operator==(otherArg);
    }
};

class GFxMovieDefImplKeyInterface : public GFxResourceKey::KeyInterface
{
    static GFxMovieDefImplKey &GetKeyData(GFxResourceKey::KeyHandle handle)
    {
        GASSERT(handle);
        return *static_cast<GFxMovieDefImplKey *>(handle);
    }

  public:
    typedef GFxResourceKey::KeyHandle KeyHandle;

    virtual void AddRef(KeyHandle hdataArg)
    {
        GetKeyData(hdataArg).AddRef();
    }
    virtual void Release(KeyHandle hdataArg)
    {
        GetKeyData(hdataArg).Release();
    }
    virtual GFxResourceKey::KeyType GetKeyType(KeyHandle hdataArg) const
    {
        GUNUSED(hdataArg);
        return GFxResourceKey::Key_Unique;
    }

    virtual size_t GetHashCode(KeyHandle hdataArg) const;
    virtual bool KeyEquals(KeyHandle hdataArg, const GFxResourceKey &otherArg);
};

#endif
