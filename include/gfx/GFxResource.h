#ifndef INC_GFXRESOURCE_H
#define INC_GFXRESOURCE_H

#include "GTypes.h"
#include "GRefCount.h"
#include "GTLTypes.h"

#include "GThreads.h"

#include "GFxString.h"
#include "GTLTypes.h"

class GFxResourceId;
class GFxResourceKey;
class GFxResource;

class GFxResourceLib;
class GFxResourceWeakLib;

class GFxResourceId
{
    UInt32 Id;

  public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask = 0x0000FFFFu,
        IdType_Bit_TypeMask = 0x0FFF0000u,

        IdType_Bit_SWF = 0x00000,
        IdType_Bit_Static = 0x10000,
        IdType_Bit_Export = 0x20000,
        IdType_Bit_GenMask = 0x30000,

        IdType_Bit_TypeShift = 18,

        InvalidId = (1 << IdType_Bit_TypeShift) | IdType_Bit_SWF
    };

    enum IdType
    {
        IdType_None = 0,
        IdType_InternalConstant = (0 << IdType_Bit_TypeShift) | IdType_Bit_Static,
        IdType_GradientImage = (1 << IdType_Bit_TypeShift) | IdType_Bit_Static,
        IdType_DynFontImage = (2 << IdType_Bit_TypeShift) | IdType_Bit_Static,
        IdType_FontImage = (1 << IdType_Bit_TypeShift) | IdType_Bit_Export,
    };

    inline explicit GFxResourceId()
    {
        Id = InvalidId;
    }
    inline explicit GFxResourceId(UInt32 resIdArg)
    {
        Id = resIdArg;
    }
    inline GFxResourceId(const GFxResourceId &srcArg)
    {
        Id = srcArg.Id;
    }
    inline GFxResourceId operator=(const GFxResourceId &srcArg)
    {
        Id = srcArg.Id;
        return *this;
    }

    bool operator==(const GFxResourceId &otherArg) const
    {
        return Id == otherArg.Id;
    }
    bool operator!=(const GFxResourceId &otherArg) const
    {
        return !operator==(otherArg);
    }

    bool operator==(UInt32 idValArg) const
    {
        return Id == idValArg;
    }
    bool operator!=(UInt32 idValArg) const
    {
        return !operator==(idValArg);
    }

    inline UInt32 GetIdValue() const
    {
        return Id;
    }

    inline UInt GetIdIndex() const
    {
        return Id & IdType_Bit_IndexMask;
    }
    inline IdType GetIdType() const
    {
        return (IdType)(Id & IdType_Bit_TypeMask);
    }

    UInt GenerateIdString(char *pbuffer, size_t bufferSize = 9) const;

    inline GFxResourceId GenerateNextId()
    {
        GASSERT(Id & IdType_Bit_GenMask);
        GASSERT((Id & IdType_Bit_IndexMask) != IdType_Bit_IndexMask);
        GFxResourceId resultVar = *this;
        Id++;
        return resultVar;
    }

    class HashOp
    {
      public:
        size_t operator()(const GFxResourceId &idrefArg)
        {
            return (idrefArg.Id ^ (idrefArg.Id >> (16 - 8)));
        }
    };
};

class GFxFileConstants
{
  public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,

        File_SWF,
        File_GFX,

        File_JPEG = 10,
        File_PNG = 11,
        File_GIF = 12,

        File_TGA = 13,
        File_DDS = 14,
        File_HDR = 15,
        File_BMP = 16,
        File_DIB = 17,
        File_PFM = 18,
        File_TIFF = 19,

        File_NextAvail = 20,
        File_Original = 65535
    };
};

struct GFxResourceFileInfo : public GRefCountBase<GFxResourceFileInfo>
{
    GFxFileConstants::FileFormatType Format;
    const struct GFxExporterInfo *pExporterInfo;
    GFxString FileName;

    GFxResourceFileInfo()
    {
        Format = GFxFileConstants::File_Unknown;
        pExporterInfo = 0;
    }
    GFxResourceFileInfo(const GFxResourceFileInfo &srcArg) : FileName(srcArg.FileName)
    {
        Format = srcArg.Format;
        pExporterInfo = srcArg.pExporterInfo;
    }

    size_t GetHashCode() const
    {
        size_t hashCodeVar = GFxString::BernsteinHashFunction(FileName.ToCStr(), FileName.GetSize());
        return hashCodeVar ^ Format;
    }
};

class GFxResourceKey
{
  public:
    enum KeyType
    {
        Key_None,
        Key_Unique,
        Key_File,
        Key_Gradient
    };

    typedef void *KeyHandle;

    class KeyInterface
    {
      public:
        virtual ~KeyInterface()
        {
        }

        virtual void AddRef(KeyHandle hdata) = 0;
        virtual void Release(KeyHandle hdata) = 0;

        virtual KeyType GetKeyType(KeyHandle hdata) const = 0;
        virtual size_t GetHashCode(KeyHandle hdata) const = 0;
        virtual bool KeyEquals(KeyHandle hdata, const GFxResourceKey &other) = 0;

        virtual const char *GetFileURL(KeyHandle) const
        {
            return 0;
        }
    };

  protected:
    KeyInterface *pKeyInterface;
    KeyHandle hKeyData;

  public:
    GFxResourceKey()
    {
        pKeyInterface = 0;
        hKeyData = 0;
    }

    GFxResourceKey(KeyInterface *kiArg, KeyHandle hkArg)
    {
        if (kiArg)
            kiArg->AddRef(hkArg);
        pKeyInterface = kiArg;
        hKeyData = hkArg;
    }

    GFxResourceKey(const GFxResourceKey &srcArg)
    {
        if (srcArg.pKeyInterface)
            srcArg.pKeyInterface->AddRef(srcArg.hKeyData);

        pKeyInterface = srcArg.pKeyInterface;
        hKeyData = srcArg.hKeyData;
    }

    GFxResourceKey &operator=(const GFxResourceKey &srcArg)
    {
        if (srcArg.pKeyInterface)
            srcArg.pKeyInterface->AddRef(srcArg.hKeyData);
        if (pKeyInterface)
            pKeyInterface->Release(hKeyData);
        pKeyInterface = srcArg.pKeyInterface;
        hKeyData = srcArg.hKeyData;
        return *this;
    }

    ~GFxResourceKey()
    {
        if (pKeyInterface)
            pKeyInterface->Release(hKeyData);
    }

    KeyType GetKeyType() const
    {
        return pKeyInterface ? pKeyInterface->GetKeyType(hKeyData) : Key_None;
    }

    const char *GetFileURL() const
    {
        return pKeyInterface ? pKeyInterface->GetFileURL(hKeyData) : 0;
    }

    bool operator==(const GFxResourceKey &otherArg) const
    {
        if (pKeyInterface && otherArg.pKeyInterface)

            return pKeyInterface->KeyEquals(hKeyData, otherArg);

        return 0;
    }

    KeyInterface *GetKeyInterface() const
    {
        return pKeyInterface;
    }
    KeyHandle GetKeyData() const
    {
        return hKeyData;
    }

    class HashOp
    {
      public:
        size_t operator()(const GFxResourceKey &keyArg)
        {
            return keyArg.pKeyInterface ? keyArg.pKeyInterface->GetHashCode(keyArg.hKeyData) : 0;
        }
    };
};

class GFxResourceLibBase : public GRefCountBase<GFxResourceLibBase>
{
  public:
    virtual void RemoveResourceOnRelease(GFxResource *pres) = 0;

    virtual void PinResource(GFxResource *pres) = 0;
    virtual void UnpinResource(GFxResource *pres) = 0;
};

class GFxResource : public GNewOverrideBase
{
    friend class GFxResourceWeakLib;

  private:
    GAtomicInt<SInt32> RefCount;

    GFxResourceLibBase *pLib;

  public:
    void AddRef();
    void Release();
    bool AddRef_NotZero();
    SInt32 GetRefCount() const;

    GFxResource()
    {
        RefCount.Value = 1;
        pLib = 0;
    }
    virtual ~GFxResource()
    {
    }

    void PinResource()
    {
        if (pLib)
            pLib->PinResource(this);
    }
    void UnpinResource()
    {
        if (pLib)
            pLib->UnpinResource(this);
    }

    void SetOwnerResourceLib(GFxResourceLibBase *libArg)
    {
        GASSERT((pLib == 0) || (libArg == 0));
        pLib = libArg;
    }

    enum ResourceType
    {

        RT_CharacterDef_Bit = 0x0080,

        RT_None = 0,
        RT_Image,
        RT_Font,

        RT_MovieDef,
        RT_SoundSample,

        RT_MovieDataDef = RT_CharacterDef_Bit | 0,
        RT_ButtonDef,
        RT_TextDef,
        RT_EditTextDef,
        RT_SpriteDef,
        RT_ShapeDef,

        RT_TypeCode_Mask = 0xFF00,
        RT_TypeCode_Shift = 8
    };

    enum ResourceUse
    {
        Use_None = 0,
        Use_Bitmap = 1,
        Use_Gradient = 2,
        Use_FontTexture = 3,

        Use_TypeCode_Mask = 0xFF,
    };

    virtual GFxResourceKey GetKey()
    {
        GASSERT(0);
        return GFxResourceKey();
    }

    virtual UInt GetResourceTypeCode() const
    {
        return MakeTypeCode(RT_None);
    }

    inline ResourceType GetResourceType() const
    {
        return (ResourceType)((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift);
    }
    inline ResourceUse GetResourceUse() const
    {
        return (ResourceUse)(GetResourceTypeCode() & Use_TypeCode_Mask);
    }

    static inline UInt MakeTypeCode(ResourceType rtArg, ResourceUse ruArg = Use_None)
    {
        return (rtArg << RT_TypeCode_Shift) | ruArg;
    }
};

class GFxResourceLib : public GRefCountBase<GFxResourceLib>
{
    friend class GFxResourceWeakLib;

    struct GFxResourcePtrHashFunc
    {
        typedef GFxResource *C;

        size_t operator()(const C &dataArg) const
        {
            return (((size_t)dataArg) >> 6) ^ ((size_t)dataArg);
        }

        static size_t get_cached_hash(const C &dataArg)
        {
            return (((size_t)dataArg) >> 6) ^ ((size_t)dataArg);
        }
        static void set_cached_hash(C &dataArg, size_t hashValueArg)
        {
            GUNUSED2(dataArg, hashValueArg);
        }
        static C &get_value(C &dataArg)
        {
            return dataArg;
        }
        static const C &get_value(const C &dataArg)
        {
            return dataArg;
        }
    };

    typedef GTL::ghash_set_uncached<GFxResource *, GFxResourcePtrHashFunc> PinHashSet;

    GFxResourceWeakLib *pWeakLib;

    PinHashSet PinSet;

  public:
    GFxResourceLib();
    ~GFxResourceLib();

    enum ResolveState
    {
        RS_Unbound,
        RS_Available,
        RS_WaitingResolve,
        RS_NeedsResolve,
        RS_Error
    };

    class ResourceSlot : public GRefCountBase<ResourceSlot>
    {
      public:
        enum ResolveState
        {
            Resolve_InProgress,
            Resolve_Success,
            Resolve_Fail
        };

      private:
        GPtr<GFxResourceWeakLib> pLib;
        volatile ResolveState State;

        GFxResource *volatile pResource;
        GFxResourceKey Key;
        GFxString ErrorMessage;

#ifndef GFC_NO_THREADSUPPORT
        GEvent ResolveComplete;
#endif

      public:
        ResourceSlot(GFxResourceWeakLib *plib, const GFxResourceKey &key);
        ~ResourceSlot();

        const GFxResourceKey &GetKey() const
        {
            return Key;
        }

        GFxResource *WaitForResolve();

        bool IsResolved() const;
        const char *GetError() const;

        void Resolve(GFxResource *pres);
        void CancelResolve(const char *perrorMessage);
    };

    class BindHandle
    {
      public:
        ResolveState State;
        union {
            GFxResource *pResource;
            ResourceSlot *pSlot;
        };

        BindHandle()
        {
            State = RS_Unbound;
            pResource = 0;
        }

        ~BindHandle()
        {
            if (State == RS_Available)
                pResource->Release();
            else if (State >= RS_WaitingResolve)
                pSlot->Release();
        }

        void Clear()
        {
            if (State == RS_Available)
                pResource->Release();
            else if (State >= RS_WaitingResolve)
            {

                pSlot->Release();
            }

            State = RS_Unbound;
            pResource = 0;
        }

        inline ResolveState GetState() const
        {
            return State;
        }
        inline bool IsAvailable() const
        {
            return State == RS_Available;
        }

        inline bool NeedsResolve() const
        {
            return State == RS_NeedsResolve;
        }

        GFxResource *WaitForResolve();

        inline GFxResource *GetResource() const
        {
            GASSERT(State == RS_Available);
            return pResource;
        }

        inline const char *GetResolveError() const
        {
            return (State >= RS_WaitingResolve) ? pSlot->GetError() : "";
        }

        inline void ResolveResource(GFxResource *resArg)
        {
            GASSERT(State == RS_NeedsResolve);
            pSlot->Resolve(resArg);
        }

        inline void CancelResolve(const char *errorMessageArg)
        {
            GASSERT(State == RS_NeedsResolve);
            pSlot->CancelResolve(errorMessageArg);
        }
    };

    inline GFxResourceWeakLib *GetWeakLib() const
    {
        return pWeakLib;
    }

    inline GFxResource *GetResource(const GFxResourceKey &k);
    inline ResolveState BindResourceKey(BindHandle *phandle, const GFxResourceKey &k);

    inline void UnpinAll();
};

class GFxResourceWeakLib : public GFxResourceLibBase
{
    friend class GFxResourceLib;
    friend class GFxResourceLib::ResourceSlot;

    typedef GFxResourceLib::ResourceSlot ResourceSlot;

    struct ResourceNode
    {
        enum NodeType
        {
            Node_Resource,
            Node_Resolver
        };

        NodeType Type;

        union {
            ResourceSlot *pResolver;
            GFxResource *pResource;
        };

        bool IsResource() const
        {
            return Type == Node_Resource;
        }

        bool operator==(const GFxResourceKey &kArg) const
        {
            GASSERT(pResource != 0);
            if (Type == Node_Resource)
                return pResource->GetKey() == kArg;
            return pResolver->GetKey() == kArg;
        }
        bool operator!=(const GFxResourceKey &kArg) const
        {
            return operator!=(kArg);
        }

        struct HashOp
        {

            size_t operator()(const ResourceNode &nodeArg) const
            {
                GASSERT(nodeArg.pResource != 0);
                GFxResourceKey kVar =
                    (nodeArg.Type == Node_Resource) ? nodeArg.pResource->GetKey() : nodeArg.pResolver->GetKey();
                return GFxResourceKey::HashOp()(kVar);
            }

            size_t operator()(const GFxResourceKey &kArg) const
            {
                return GFxResourceKey::HashOp()(kArg);
            }
        };
    };

    GFxResourceLib *pStrongLib;
    GLock ResourceLock;

    GTL::ghash_set<ResourceNode, ResourceNode::HashOp> Resources;

  public:
    GFxResourceWeakLib(GFxResourceLib *pstrongLib);
    ~GFxResourceWeakLib();

    typedef GFxResourceLib::BindHandle BindHandle;
    typedef GFxResourceLib::ResolveState ResolveState;

    GFxResource *GetResource(const GFxResourceKey &k);

    ResolveState BindResourceKey(BindHandle *phandle, const GFxResourceKey &k);

    bool IsPinned(GFxResource *pres);
    void PinResource(GFxResource *pres);
    void UnpinResource(GFxResource *pres);
    void UnpinAll();

    virtual void RemoveResourceOnRelease(GFxResource *pres);

    inline GFxResourceLib *GetResourceLib() const
    {
        return pStrongLib;
    }
};

inline GFxResource *GFxResourceLib::GetResource(const GFxResourceKey &kArg)
{
    return pWeakLib->GetResource(kArg);
}
inline GFxResourceLib::ResolveState GFxResourceLib::BindResourceKey(GFxResourceLib::BindHandle *handleArg,
                                                                    const GFxResourceKey &kArg)
{
    return pWeakLib->BindResourceKey(handleArg, kArg);
}
inline void GFxResourceLib::UnpinAll()
{
    return pWeakLib->UnpinAll();
}

#endif
