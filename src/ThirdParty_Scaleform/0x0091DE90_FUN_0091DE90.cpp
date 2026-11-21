class GRefCountBaseImpl;

struct GRefCountImpl {
    void (__thiscall* addRef)(GRefCountBaseImpl*);
    void (__fastcall* release)(GRefCountBaseImpl*, int);
};

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int refCount;
    GRefCountImpl* refOps;
    void* unkC;
};

template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GImageInfoBase : public GRefCountBase<GImageInfoBase> {};

template<class T> struct GPtr {
    T* pObject;

    __forceinline GPtr() {
        static_cast<T* volatile&>(pObject) = 0;
    }
};

struct GFxResourceKey {
    struct KeyInterface {
        virtual ~KeyInterface();
        virtual void AddRef(void*) = 0;
        virtual void Release(void*) = 0;
    };

    KeyInterface* iface;
    void* handle;
};

class GNewOverrideBase {};
class GFxResourceWeakLib;

class GFxResource : public GNewOverrideBase {
public:
    virtual ~GFxResource() throw();
    int refCount;
    GFxResourceWeakLib* volatile weakLib;

    __forceinline GFxResource() {
        refCount = 1;
        weakLib = 0;
    }
};

class GFxImageResource : public GFxResource {
public:
    GPtr<GImageInfoBase> image;
    GFxResourceKey key;
    volatile unsigned unk18;

    GFxImageResource(GImageInfoBase*, const GFxResourceKey&, unsigned) throw();
};

// Constructs an image resource and retains its image and resource key.
// FUNCTION: 0x0091DE90
GFxImageResource::GFxImageResource(GImageInfoBase* source, const GFxResourceKey& sourceKey,
                                   unsigned use) throw() {
    key.iface = 0;
    key.handle = 0;

    if (source)
        source->refOps->addRef(source);
    if (image.pObject)
        image.pObject->refOps->release(image.pObject, 0);
    image.pObject = source;

    if (sourceKey.iface)
        sourceKey.iface->AddRef(sourceKey.handle);
    if (key.iface)
        key.iface->Release(key.handle);
    key.iface = sourceKey.iface;
    key.handle = sourceKey.handle;
    unk18 = use;
}
