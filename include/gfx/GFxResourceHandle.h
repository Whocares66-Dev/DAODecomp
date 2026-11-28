#ifndef INC_GFXRESOURCEHANDLE_H
#define INC_GFXRESOURCEHANDLE_H

#include "GFxResource.h"

class GFxResourceHandle;

struct GFxResourceBindData;
class GFxResourceBinding;
class GFxResourceData;

class GFxResourceHandle
{
  public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };

  protected:
    HandleType HType;
    union {
        UInt BindIndex;
        GFxResource *pResource;
    };

  public:
    GFxResourceHandle()
    {
        HType = RH_Pointer;
        pResource = 0;
    }

    explicit GFxResourceHandle(GFxResource *resourceArg)
    {
        HType = RH_Pointer;
        pResource = resourceArg;
        if (resourceArg)
            resourceArg->AddRef();
    }

    GFxResourceHandle(HandleType typeIndexArg, UInt indexArg)
    {
        GUNUSED(typeIndexArg);
        GASSERT(typeIndexArg == RH_Index);
        HType = RH_Index;
        BindIndex = indexArg;
    }

    GFxResourceHandle(const GFxResourceHandle &srcArg)
    {
        HType = srcArg.HType;
        pResource = srcArg.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }

    ~GFxResourceHandle()
    {
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
    }

    void Assign(const GFxResourceHandle &other); // 0x00910240

    GFxResourceHandle &operator=(const GFxResourceHandle &srcArg)
    {
        if ((srcArg.HType == RH_Pointer) && srcArg.pResource)
            srcArg.pResource->AddRef();
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
        HType = srcArg.HType;
        pResource = srcArg.pResource;
        return *this;
    }

    inline bool Equals(const GFxResourceHandle &otherArg) const
    {
        return (HType == otherArg.HType) && (pResource == otherArg.pResource);
    }

    inline bool IsNull() const
    {
        return (HType == RH_Pointer) && (pResource == 0);
    }

    inline bool IsIndex() const
    {
        return (HType == RH_Index);
    }
    inline UInt GetBindIndex() const
    {
        GASSERT(IsIndex());
        return BindIndex;
    }

    inline GFxResource *GetResourcePtr() const
    {
        return (HType == RH_Pointer) ? pResource : 0;
    };

    inline GFxResource *GetResource(const GFxResourceBinding *pbindings) const;

    inline GFxResource *GetResourceAndBinding(GFxResourceBinding *pbindings, GFxResourceBinding **presBinding) const;
};

template <class C> class GFxResourcePtr : public GFxResourceHandle
{
  public:
    GFxResourcePtr() : GFxResourceHandle()
    {
    }
    GFxResourcePtr(C *pres) : GFxResourceHandle(pres)
    {
    }
    GFxResourcePtr(const GFxResourcePtr &src) : GFxResourceHandle(src)
    {
    }

    GFxResourcePtr<C> &operator=(const GFxResourcePtr<C> &other)
    {
        *((GFxResourceHandle *)this) = (const GFxResourceHandle &)other;
        return *this;
    }

    GFxResourcePtr<C> &operator=(C *pres)
    {
        if (pres)
            pres->AddRef();
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
        HType = RH_Pointer;
        pResource = pres;
        return *this;
    }

    bool operator==(const GFxResourcePtr<C> &other) const
    {
        return ((HType == other.HType) && (pResource == other.pResource));
    }
    bool operator!=(const GFxResourcePtr<C> &other) const
    {
        return !operator==(other);
    }

    void SetFromHandle(const GFxResourceHandle &src)
    {
        *((GFxResourceHandle *)this) = src;
    }
};

struct GFxResourceBindData
{

    GPtr<GFxResource> pResource;
    GFxResourceBinding *pBinding;

    GFxResourceBindData()
    {
        pBinding = 0;
    }
    GFxResourceBindData(const GFxResourceBindData &srcArg)
    {
        pResource = srcArg.pResource;
        pBinding = srcArg.pBinding;
    }

    GFxResourceBindData &operator=(const GFxResourceBindData &srcArg)
    {
        pResource = srcArg.pResource;
        pBinding = srcArg.pBinding;
        return *this;
    }
};

class GFxResourceBinding
{

    friend class GFxMovieDefImpl;

  private:
    volatile UInt ResourceCount;
    GFxResourceBindData *volatile pResources;

    mutable GLock ResourceLock;

    volatile bool Frozen;

    union {
        GFxResource *pOwnerDefRes;
        class GFxMovieDefImpl *pOwnerDefImpl;
    };

  public:
    GFxResourceBinding();
    ~GFxResourceBinding();

    void Destroy();

    void SetOwnerDefImpl(class GFxMovieDefImpl *ownerArg)
    {
        GLock::Locker lockVar(&ResourceLock);
        pOwnerDefImpl = ownerArg;
    }

    class GFxMovieDefImpl *GetOwnerDefImpl() const
    {
        return pOwnerDefImpl;
    }

    class GFxMovieDefImpl *GetOwnerDefImplAddRef() const
    {
        GLock::Locker lockVar(&ResourceLock);
        if (pOwnerDefRes)
            pOwnerDefRes->AddRef();
        return pOwnerDefImpl;
    }

    void SetBindData(UInt index, const GFxResourceBindData &bd);

    void GetResourceData_Locked(GFxResourceBindData *pdata, UInt index) const;

    inline void GetResourceData(GFxResourceBindData *dataArg, UInt indexArg) const
    {

        if (Frozen && (indexArg < ResourceCount))
            *dataArg = pResources[indexArg];
        else
            GetResourceData_Locked(dataArg, indexArg);
    }

    GFxResourceBindData GetResourceData(const GFxResourceHandle &hArg)
    {
        GFxResourceBindData bdVar;

        if (hArg.IsIndex())
            GetResourceData(&bdVar, hArg.GetBindIndex());
        else
        {
            bdVar.pBinding = this;
            bdVar.pResource = hArg.GetResourcePtr();
        }
        return bdVar;
    }

    UInt GetResourceCount() const
    {
        return ResourceCount;
    }

    void Freeze()
    {
        Frozen = 1;
    }

    template <class C> C *operator[](const GFxResourcePtr<C> &ref) const
    {
        return static_cast<C *>(ref.GetResource(this));
    }
};

inline GFxResource *GFxResourceHandle::GetResource(const GFxResourceBinding *bindingArg) const
{
    if (HType == RH_Pointer)
        return pResource;

    GFxResourceBindData rbdVar;
    bindingArg->GetResourceData(&rbdVar, BindIndex);
    return rbdVar.pResource;
}

inline GFxResource *GFxResourceHandle::GetResourceAndBinding(GFxResourceBinding *bindingArg,
                                                             GFxResourceBinding **resBindingArg) const
{
    if (HType == RH_Pointer)
    {
        *resBindingArg = bindingArg;
        return pResource;
    }

    GFxResourceBindData rbdVar;
    bindingArg->GetResourceData(&rbdVar, BindIndex);
    *resBindingArg = rbdVar.pBinding;
    return rbdVar.pResource;
}

class GFxLoadStates;

class GFxResourceData
{
  public:
    typedef void *DataHandle;

    class DataInterface
    {
      public:
        virtual ~DataInterface()
        {
        }

        virtual void AddRef(DataHandle hdataArg)
        {
            GASSERT(hdataArg);
            ((GRefCountBaseImpl *)hdataArg)->AddRef();
        }
        virtual void Release(DataHandle hdataArg)
        {
            GASSERT(hdataArg);
            ((GRefCountBaseImpl *)hdataArg)->Release();
        }

        virtual bool CreateResource(DataHandle hdata, GFxResourceBindData *pbindData, GFxLoadStates *plp) const = 0;
    };

  protected:
    DataInterface *pInterface;
    DataHandle hData;

  public:
    GFxResourceData()
    {
        pInterface = 0;
        hData = 0;
    }

    GFxResourceData(DataInterface *kiArg, DataHandle hkArg)
    {
        if (kiArg)
            kiArg->AddRef(hkArg);
        pInterface = kiArg;
        hData = hkArg;
    }

    GFxResourceData(const GFxResourceData &srcArg)
    {
        if (srcArg.pInterface)
            srcArg.pInterface->AddRef(srcArg.hData);
        pInterface = srcArg.pInterface;
        hData = srcArg.hData;
    }

    ~GFxResourceData()
    {
        if (pInterface)
            pInterface->Release(hData);
    }

    GFxResourceData &operator=(const GFxResourceData &srcArg)
    {
        if (srcArg.pInterface)
            srcArg.pInterface->AddRef(srcArg.hData);
        if (pInterface)
            pInterface->Release(hData);
        pInterface = srcArg.pInterface;
        hData = srcArg.hData;
        return *this;
    }

    bool IsValid() const
    {
        return pInterface != 0;
    }

    DataInterface *GetDataInterface() const
    {
        return pInterface;
    }
    DataHandle GetData() const
    {
        return hData;
    }

    bool CreateResource(GFxResourceBindData *bindDataArg, GFxLoadStates *lpArg) const
    {
        return pInterface ? pInterface->CreateResource(hData, bindDataArg, lpArg) : 0;
    }
};

#endif
