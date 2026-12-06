// The original translation unit of 0x008477B0..0x0084AC60, functions in exe order (tools/tu_restore.py). tu_map cuts it
// into TexturePool, TextureLoadTask and PendingLoads objects, but ChunkPool<TextureLoadTask>'s member templates
// (0x00849C50.. 0x0084A740) sit between TexturePool's functions and TextureLoadTask's, the way VC8 emits a unit's
// template wave before the functions that wait on it (dev/no-order-roadmap.md section 18), so they are one object.
// 0x0084AC60 starts the next one.

#include "PCH/GraphicsPCH.h"
#include "TexManager/TexturePool.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "ECBase/ECString.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/Texture2D.h"
#include "Multithreading/ScopedLock.h"

extern Eclipse::IGraphicsInternal *g_graphics;

typedef ECBase::ECDynArray<TexManager::PoolEntry> PoolEntries;

typedef Map<TexManager::TextureShape, PoolEntries> ShapeTable;

typedef std::_Tree<std::_Tmap_traits<TexManager::TextureShape, PoolEntries, std::less<TexManager::TextureShape>,
                                     std::allocator<std::pair<const TexManager::TextureShape, PoolEntries> >, false> >
    ShapeTree;

template __declspec(noinline) ShapeTree::iterator ShapeTree::erase(iterator first, iterator last);

// (removed noinline on _Tidy which poisoned ~ECDynArray<Spec> and ~ECDynArray<PoolEntry>)

template <> inline __declspec(noinline) ShapeTree::iterator ShapeTree::find(const key_type &key)
{
    iterator found = lower_bound(key);
    return found == end() || _DEBUG_LT_PRED(this->comp, key, _Key(found._Mynode())) ? end() : found;
}

template __declspec(noinline) void ShapeTree::_Erase(_Nodeptr);

template __declspec(noinline) PoolEntries &ShapeTable::Tree::operator[](const TexManager::TextureShape &);

template __declspec(noinline) ShapeTree::_Nodeptr ShapeTree::_Buynode();

namespace TexManager
{
extern bool g_texturePoolEnabled;

}

#include <math.h>
#include "dao_vc8_intrin.h"
#include "Math/Float4.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <windows.h>
#include "TexManager.h"
#include "TexManager/DDS.h"
#include "TexManager/DDSResourceHelper.h"
#include "TexManager/FillTGADataOp.h"
#include "TexManager/PendingLoads.h"
#include "ChunkPool.h"
#include "TexManager/TextureLoadTask.h"
#include "SmartData/Attribute.h"
#include "TexManager/TextureManager.h"
#include "ECBase/ECStringHashParams.h"
#include "Multithreading/ThreadManager.h"

namespace Multithreading
{
void Yield();
}

typedef stdext::_Hmap_traits<ECBase::ECString, TexManager::TextureLoadTask *,
                             stdext::hash_compare<ECBase::ECString, std::less<ECBase::ECString> >,
                             std::allocator<std::pair<const ECBase::ECString, TexManager::TextureLoadTask *> >, false>
    PendingLoadMapTraits;
template <> __forceinline PendingLoadMapTraits::_Hmap_traits(const key_compare &) : comp()
{
}

template __declspec(noinline) TexManager::TextureLoadTask *&stdext::hash_map<
    ECBase::ECString, TexManager::TextureLoadTask *>::operator[](const ECBase::ECString &);
#include "TexManager/TextureLoadTaskPool.h"
#include "ECBase/ECDynArrayOps.h"
#include <new>
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Graphics/Texture.h"
#include "Graphics/TextureCubeMap.h"
#include "Graphics/TextureVolume.h"
#include <d3d9.h>
#include <string.h>
#include <ddraw.h>
#include "Graphics/LockedRect.h"

template <> void std::vector<void *>::push_back(void *const &);

template __declspec(noinline) void std::vector<TexManager::TextureLoadTask *>::resize(unsigned int);

extern unsigned int g_streamingThreadId;

namespace TexManager
{
extern unsigned int *g_threadLoadingSlots[2];

extern ECBase::ECString g_threadLoadingNames[2];

extern bool g_asyncLoadingEnabled;

extern bool g_texturePoolEnabled;

// VC8 passes the manager in ecx and this one-word handle reference on the
// stack.
struct TextureReference
{
    TextureManager::TexturePtr *handle;
};

void __fastcall ColorizeMipLevels(TextureManager *manager, TextureReference texture);

Graphics::TextureVolume *CreateVolumeTextureFallback(const DDSFileHeader *, const void *, Graphics::GraphicsDriver *,
                                                     const DDSFormat *, int);

Graphics::TextureCubeMap *CreateCompressedCubeTextureFromDDS(const DDSFileHeader *, const void *,
                                                             Graphics::GraphicsDriver *, const DDSFormat *, int);

void *CreateCompressedVolumeTextureFromDDS(const DDSFileHeader *, const void *, Graphics::GraphicsDriver *,
                                           const DDSFormat *, int);

} // namespace TexManager

extern ECBase::ECString g_gpuMemoryOverTextureName;

extern ECBase::ECString g_imageExtensionDds;

extern ECBase::ECString g_imageExtensionTga;

extern ECBase::ECString g_imageExtensionPng;

extern ECBase::ECString g_imageExtensionJpg;

#include "ECBase/ECDynArray.h"
#include "Graphics/DeviceStatePair.h"
#include "GFxMovieView.h"
#include "GuiMovieEntry.h"
#include "GraphicsStructures/ClothAttachment.h"
#include "SmartData/TokenPath.h"
#include "Gff4/ListReader.h"
#include "CCArea.h"
#include "MapTrail.h"
#include "EC/Cutscene/Actor.h"
#include "D3DDriver/ShaderMember.h"
#include "Eclipse/GroupedInputMappings.h"
#include "Math/Vector3.h"
#include "Multithreading/SynchSafePointer.h"
#include "Graphics/Material.h"
#include "EC/Cutscene/Actor/ActionFrameBufferEffect.h"
#include "Resource.h"

// FUNCTION: 0x00AD3AF0 `dynamic initializer for 'ECBase::ECDynArray<TexManager::PoolEntry>::s_default''
template <> TexManager::PoolEntry ECBase::ECDynArray<TexManager::PoolEntry>::s_default = TexManager::PoolEntry();

// The array members the units that call them declare out of line (body-less `template<>` declarations) and the exe
// emits as one COMDAT per element type. Explicit instantiations of the template's own bodies; where the exe's
// default element differs from what the compiler builds for T() the body is written out.

using namespace ECBase;

// FUNCTION: 0x008477B0
void TexManager::TexturePool::AddTextureSize(Graphics::TextureInternal *texture)
{
    int memory = 0;
    int videoMemory = 0;
    texture->GetMemoryFootprint(&memory, &videoMemory);
    unk64 += memory;
    pooledBytes += videoMemory;
}

// FUNCTION: 0x008477F0
void TexManager::TexturePool::SubtractTextureSize(Graphics::TextureInternal *texture)
{
    int memory = 0;
    int videoMemory = 0;
    texture->GetMemoryFootprint(&memory, &videoMemory);
    unk64 -= memory;
    pooledBytes -= videoMemory;
}

// FUNCTION: 0x00847830
Graphics::TextureInternal *TexManager::TexturePool::CreatePooledDeviceTexture(const TextureShape *shape,
                                                                              Graphics::GraphicsDriver *renderer)
{
    Graphics::Texture2D *texture = renderer->CreateTexture2D(shape->a, shape->b, shape->c, 0, shape->d, shape->e);
    if (texture == 0)
    {
        return 0;
    }
    texture->flag1C = true;
    return texture;
}

// FUNCTION: 0x00847870
bool TexManager::TextureShape::operator<(const TextureShape &other) const
{
    return (a < other.a) || (a == other.a && b < other.b) || (a == other.a && b == other.b && c < other.c) ||
           (a == other.a && b == other.b && c == other.c && d < other.d) ||
           (a == other.a && b == other.b && c == other.c && d == other.d && e < other.e);
}

// FUNCTION: 0x008478F0
void TexManager::EnableTexturePool()
{
    g_texturePoolEnabled = true;
}

// The pool calls the shape map's lookup with the map subobject as this.
// FUNCTION: 0x00847BE0
template <> ShapeTable::Iterator ShapeTable::TryFind(const TexManager::TextureShape &shape)
{
    Iterator result;
    Tree::iterator found = entries.find(shape);
    if (found != entries.end())
    {
        result.valid = true;
        result.it = found;
    }
    return result;
}

// FUNCTION: 0x00847C80
void TexManager::TexturePool::RecreateTextures()
{
    if (g_graphics->f_c8)
    {
        ShapeTable::Iterator it;
        for (shapes.Begin(it); it.valid; shapes.Next(it))
        {
            PoolEntries &entries = const_cast<PoolEntries &>(shapes.Value(it));
            for (unsigned i = 0; i < entries.size(); ++i)
            {
                if (entries[i].inUse)
                {
                    entries[i].texture->flag1C = false;
                    Graphics::GetSubmitDriver()->DestroyTexture(entries[i].texture);
                    D3DDriver::D3DGraphicsDriverManager *manager = D3DDriver::D3DGraphicsDriverManager::Get();
                    const TextureShape *shape;
                    if (it.valid)
                        static_cast<const TextureShape *volatile &>(shape) = &it.it->first;
                    else
                        static_cast<const TextureShape *volatile &>(shape) = &shapes.key;
                    PoolEntry &entry = entries[i];
                    entry.texture = CreatePooledDeviceTexture(shape, manager->GetCurrentDriver());
                }
            }
        }
    }
}

// FUNCTION: 0x008481F0
void TexManager::TexturePool::DestroyFreeTextures(int limit)
{
    if (freeCount <= 0)
    {
        return;
    }

    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    int destroyed = 0;
    ShapeTable::Iterator cursor((ShapeTable::Iterator::UninitTag()));
    shapes.Begin(cursor);
    while (cursor.valid)
    {
        PoolEntries &entries = const_cast<PoolEntries &>(shapes.Value(cursor));
        for (unsigned index = 0; index < entries.size(); ++index)
        {
            if (entries[index].inUse == true)
            {
                SubtractTextureSize(entries[index].texture);
                entries[index].texture->flag1C = false;
                Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
                driver->DestroyTexture(entries[index].texture);
                entries[index].texture = 0;
                entries.VectorEraseAt(index);
                --freeCount;
                ++destroyed;
                --index;
                if (destroyed >= limit)
                {
                    return;
                }
            }
        }
        shapes.Next(cursor);
    }
}

// FUNCTION: 0x00848410
void TexManager::TexturePool::ReleaseTexture(void *ptr)
{
    Graphics::TextureInternal *texture = static_cast<Graphics::TextureInternal *>(ptr);
    if (!g_texturePoolEnabled)
    {
        if (texture)
        {
            delete texture;
        }
        return;
    }
    if (pooledBytes >= 0x9600000)
    {
        DestroyFreeTextures(10);
    }

    TextureShape shape;
    shape.a = texture->GetWidth();
    shape.b = texture->GetHeight();
    shape.c = texture->GetLevels();
    shape.d = texture->GetFormat();
    shape.e = texture->GetPool();

    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    ShapeTable::Iterator found((ShapeTable::Iterator::UninitTag()));
    found = shapes.TryFind(shape);
    if (found.valid)
    {
        PoolEntries &entries = *shapes.ValuePtr(found);
        for (unsigned i = 0; i < entries.size(); ++i)
        {
            if (entries[i].texture == texture)
            {
                if (entries[i].texture && entries[i].texture->HasDeviceTexture())
                {
                    entries[i].inUse = true;
                    ++freeCount;
                }
                else
                {
                    entries[i].texture->flag1C = false;
                    SubtractTextureSize(entries[i].texture);
                    Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
                    driver->DestroyTexture(entries[i].texture);
                    entries.VectorEraseAt(i);
                }
                break;
            }
        }
    }
}

// FUNCTION: 0x008486A0 std::vector<TexManager::TexturePool::Spec>::reserve
template __declspec(noinline) void std::vector<TexManager::TexturePool::Spec>::reserve(size_type count);

// FUNCTION: 0x008488A0
template <> inline __declspec(noinline) void ECBase::ECDynArray<TexManager::TexturePool::Spec>::Reserve(unsigned int n)
{
    if (n > this->InlineSize())
    {
        this->reserve(n);
    }
}

namespace ECBase
{
// FUNCTION: 0x008488E0 ECBase::ECDynArray<TexManager::TexturePool::Spec>::ECDynArray
// the default element is all zero words

template <> __forceinline void ECDynArrayResizeDefault(std::vector<TexManager::TexturePool::Spec> &v, unsigned int n)
{
    TexManager::TexturePool::Spec zero;
    memset(&zero, 0, sizeof zero);
    v.resize(n, zero);
}
} // namespace ECBase

// FUNCTION: 0x008490A0
void TexManager::TexturePool::DestroyAll()
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    ShapeTable *table = &shapes;
    ShapeTable::Iterator cursor;
    unsigned count = table->entries.size();
    if (count == 0)
    {
        cursor.valid = false;
    }
    else
    {
        cursor.it = table->entries.begin();
        cursor.valid = true;
    }
    while (cursor.valid)
    {
        PoolEntries &entries = const_cast<PoolEntries &>(shapes.Value(cursor));
        for (unsigned i = 0; i < entries.size(); ++i)
        {
            entries[i].texture->flag1C = false;
            SubtractTextureSize(entries[i].texture);
            Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
            driver->DestroyTexture(entries[i].texture);
            entries[i].texture = 0;
        }
        if (cursor.valid)
        {
            cursor.it._Inc();
            if (cursor.it == table->entries.end())
            {
                cursor.valid = false;
            }
        }
    }
    table->entries.clear();
    freeCount = 0;
}

// The constructor initializes the engine map's default array at +0x20.
// FUNCTION: 0x008495B0
template <> __declspec(noinline) ShapeTable::Map(PoolEntries value)
{
    defaultValue = value;
}

// FUNCTION: 0x00849780
TexManager::TexturePool::~TexturePool()
{
    DestroyAll();
}

#pragma inline_depth(0)
// FUNCTION: 0x00849820
void TexManager::TexturePool::PreallocateTextures()
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    Graphics::GraphicsDriver *renderer = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    unsigned i = 0;
    if (specs.size() > 0)
    {
        do
        {
            Spec *spec;
            if (i < specs.InlineSize())
                spec = &((Spec *volatile &)specs.RawFirstRef())[i];
            else
                spec = &ECBase::ECDynArray<Spec>::s_default;
            unsigned k = 0;
            if (spec->count > 0)
            {
                do
                {
                    PoolEntry entry;
                    entry.texture = CreatePooledDeviceTexture(spec, renderer);
                    entry.inUse = true;
                    AddTextureSize(entry.texture);
                    std::vector<PoolEntry> &entries = shapes.entries[*spec];
                    entries.push_back(entry);
                    ++freeCount;
                    ++k;
                } while (k < spec->count);
            }
            ++i;
        } while (i < specs.size());
    }
}
#pragma inline_depth(255)

// FUNCTION: 0x00849960
bool TexManager::TexturePool::Initialize(const ECBase::ECString &)
{
    if (g_texturePoolEnabled)
    {
        DestroyAll();
        PreallocateTextures();
    }
    return true;
}

// FUNCTION: 0x00849980
void *TexManager::TexturePool::AcquireTexture(int width, int height, int mips, int format, int flags)
{
    TextureShape shape;
    shape.a = width;
    shape.b = height;
    shape.c = mips;
    shape.d = format;
    shape.e = flags;

    Graphics::GraphicsDriver *renderer = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);

    if (!g_texturePoolEnabled)
    {
        return CreatePooledDeviceTexture(&shape, renderer);
    }

    ShapeTable::Iterator r((ShapeTable::Iterator::UninitTag()));
    r = shapes.TryFind(shape);
    if (r.valid)
    {
        ECBase::ECDynArray<PoolEntry> &entries = r.it->second;
        for (unsigned int i = 0; i < entries.size(); ++i)
        {
            if (entries[i].inUse)
            {
                entries[i].inUse = false;
                --freeCount;
                return entries[i].texture;
            }
        }
    }

    if (unk10 == 0)
    {
        Graphics::TextureInternal *tex = CreatePooledDeviceTexture(&shape, renderer);
        PoolEntry entry;
        entry.texture = tex;
        if (tex != 0)
        {
            entry.inUse = false;
            AddTextureSize(tex);
            std::vector<PoolEntry> &vec = shapes.entries[shape];
            vec.push_back(entry);
            return tex;
        }
    }
    return 0;
}

// FUNCTION: 0x00849B90
TexManager::TexturePool::TexturePool() : specs(0), unk10(0), shapes(PoolEntries(0)), mutex(true, 0)
{
    unk64 = 0;
    pooledBytes = 0;
    freeCount = 0;
    specs.Reserve(0x20);
    Initialize(L"");
}

namespace std
{
template <> void vector<void *>::_Tidy() throw();
} // namespace std
template <> inline ECBase::ECDynArray<void *>::~ECDynArray()
{
}

// FUNCTION: 0x00849C50 ECBase::ECDynArray<TexManager::TextureLoadTask *>::operator[]
template __declspec(noinline) TexManager::TextureLoadTask *const &ECBase::ECDynArray<
    TexManager::TextureLoadTask *>::operator[](unsigned int) const;

// From src/Rendering/0x00849C80_TexManager_TextureLoadTaskPool_Free.cpp
// FUNCTION: 0x00849C80
template <> void ChunkPool<TexManager::TextureLoadTask>::Release(TexManager::TextureLoadTask **ptr)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = records.IndexOf(*ptr);
    if (idx == 0xffffffff)
    {
        return;
    }
    if (idx >= usedCount)
    {
        return;
    }
    (*ptr)->~TextureLoadTask();
    usedCount = usedCount - 1;
    records[idx] = records[usedCount];
    records[usedCount] = *ptr;
    *ptr = 0;
}

// From src/Rendering/0x00849DA0_TexManager_TextureLoadTaskPool_FreeAll.cpp
// FUNCTION: 0x00849DA0
template <> void ChunkPool<TexManager::TextureLoadTask>::ReleaseAll()
{
    for (unsigned int i = 0; i < usedCount; ++i)
    {
        TexManager::TextureLoadTask **ptr = records.GetOrDefault(i);
        Release(ptr);
    }
    usedCount = 0;
}

// From
// src/Rendering/0x00849DF0_TexManager_TextureLoadTaskPool_TextureLoadTaskPool.cpp
// FUNCTION: 0x00849DF0
template <> ChunkPool<TexManager::TextureLoadTask>::~ChunkPool()
{
    ReleaseAll();
    for (unsigned int i = 0; i < chunks.size(); ++i)
    {
        ::operator delete(*chunks.GetOrDefault(i));
    }
}

template <> void std::vector<void *>::push_back(void *const &);
template __declspec(noinline) void std::vector<TexManager::TextureLoadTask *>::resize(unsigned int);

// FUNCTION: 0x0084A4D0
template <> bool ChunkPool<TexManager::TextureLoadTask>::Grow(unsigned int count)
{
    unsigned n = count;
    if (count <= 1)
        n = 1;
    TexManager::TextureLoadTask *block =
        static_cast<TexManager::TextureLoadTask *>(::operator new(n * sizeof(TexManager::TextureLoadTask)));
    if (!block)
        return false;
    void *&chunk = reinterpret_cast<void *&>(count);
    chunk = block;
    chunks.push_back(chunk);
    ECBase::ECDynArray<TexManager::TextureLoadTask *> &list = records;
    unsigned idx = list.InlineSize();
    list.resize(idx + n);
    if (n > 0)
    {
        count = idx * sizeof(TexManager::TextureLoadTask *);
        do
        {
            TexManager::TextureLoadTask **slot;
            if (list.RawFirst() == 0 || idx >= list.InlineSize())
            {
                slot = &ECBase::ECDynArray<TexManager::TextureLoadTask *>::s_default;
            }
            else
            {
                slot = list.RawFirst();
                _ReadWriteBarrier();
                slot = reinterpret_cast<TexManager::TextureLoadTask **>(reinterpret_cast<char *>(slot) + count);
            }
            _ReadWriteBarrier();
            count += sizeof(TexManager::TextureLoadTask *);
            *slot = block;
            ++idx;
            ++block;
            --n;
        } while (n != 0);
    }
    return true;
}

// From src/Rendering/0x0084A580_TexManager_TextureLoadTaskPool_Alloc.cpp
// FUNCTION: 0x0084A580
template <> TexManager::TextureLoadTask *ChunkPool<TexManager::TextureLoadTask>::Acquire()
{
    TexManager::TextureLoadTask *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int count = records.size();
        unsigned int idx = usedCount;
        if (idx < count)
        {
            usedCount = idx + 1;
            result = records[idx];
        }
        else
        {
            if (count <= 1)
            {
                count = 1;
            }
            if (Grow(count))
            {
                idx = usedCount;
                usedCount = idx + 1;
                const ECBase::ECDynArray<TexManager::TextureLoadTask *> &tasks = records;
                result = tasks[idx];
            }
        }
        lock.Unlock();
    }
    return result;
}

// From
// src/Rendering/0x0084A740_TexManager_TextureLoadTaskPool_TextureLoadTaskPool.cpp
// FUNCTION: 0x0084A740
template <> ChunkPool<TexManager::TextureLoadTask>::ChunkPool(unsigned int initialCount) : usedCount(0), mutex(false, 0)
{
    if (initialCount > 0)
    {
        Grow(initialCount);
    }
}

// PendingLoads' base constructor, folded with the other pointer-sized maps' constructors.
// FUNCTION: 0x0084A7D0
template <>
inline __declspec(noinline) StringMap<TexManager::TextureLoadTask *, ECBase::ECString>::StringMap(
    TexManager::TextureLoadTask *value)
    : defaultValue(value)
{
}

// FUNCTION: 0x0084A840
TexManager::TextureLoadTask::TextureLoadTask() : Multithreading::Task(5), texture(0), done(false)
{
}

// FUNCTION: 0x0084A8C0
TexManager::TextureLoadTask::~TextureLoadTask()
{
}

// FUNCTION: 0x0084A930
int TexManager::TextureLoadTask::Execute(float unused)
{
    if (res.State() == 1)
    {
        return 2;
    }
    if (res.State() == 2)
    {
        TexManager::TextureManager *tm = TexManager::TextureManager::Get();
        Multithreading::SynchSafePointer<Graphics::Texture> local = tm->LoadTextureResource(name, &res, 0, flag);
        if (local.target != 0)
        {
            local.Get()->ownsNative = false;
            texture.Get()->LockMutex();
            int v = ((SmartData::Attribute<int> *)local.Get())->Get();
            texture.Get()->SetNativeTexture(reinterpret_cast<Graphics::TextureInternal *>(v));
            texture.Get()->ownsNative = true;
            texture.Get()->UnlockMutex();
        }
    }
    done = true;
    return 3;
}

// FUNCTION: 0x0084AA60
TexManager::PendingLoads::PendingLoads() : StringMap<TextureLoadTask *, ECBase::ECString>(0), pool(0x400)
{
}

// FUNCTION: 0x0084AAC0
TexManager::PendingLoads::~PendingLoads()
{
    Cursor cursor = First();
    while (cursor.second)
    {
        TextureLoadTask *task = GetValue(cursor);
        pool.Release(&task);
        Next(cursor);
    }
    map.clear();
}

// FUNCTION: 0x0084ABB0
void TexManager::PendingLoads::WaitAndClear()
{
    Cursor cursor = First();
    while (cursor.second)
    {
        TextureLoadTask *task = GetValue(cursor);
        TextureLoadTask *__restrict rt = task;
        TextureLoadTask *p = task;
        if (!rt->done)
        {
            do
            {
                Multithreading::Yield();
            } while (!task->done);
        }
        pool.Release(&p);
        Next(cursor);
    }
    map.clear();
}

template __declspec(noinline) TexManager::TextureLoadTask *&stdext::hash_map<
    ECBase::ECString, TexManager::TextureLoadTask *>::operator[](const ECBase::ECString &);

// FUNCTION: 0x0084AC60
TexManager::TextureLoadTask *TexManager::TextureLoadTaskPool::AllocateTask()
{
    TextureLoadTask *t = Acquire();
    if (t)
    {
        new (t) TextureLoadTask();
    }
    return t;
}

// FUNCTION: 0x0084ACC0
Multithreading::SynchSafePointer<Graphics::Texture> TexManager::PendingLoads::QueueLoad(ECBase::ECString *name,
                                                                                        int flag,
                                                                                        const Resources &resource)
{
    Graphics::Texture *tex = 0;
    ECBase::ECString lowered = ((ECBase::ECString *)name)->ToLowerAscii();
    tex = new Graphics::Texture();
    if (tex == 0)
    {
        return Multithreading::SynchSafePointer<Graphics::Texture>(0);
    }
    TexManager::TextureManager *tm = TexManager::TextureManager::Get();
    tex->SetNativeTexture(tm->submitResource);
    tex->ownsNative = false;
    Multithreading::SynchSafePointer<Graphics::Texture> texture(tex);
    if (map.size() >= 0x400)
        WaitAndClear();
    TextureLoadTask *task = static_cast<TextureLoadTaskPool *>(&pool)->AllocateTask();
    if (task != 0)
    {
        task->name = *name;
        if (task->name.find(L'.', 0) == -1)
            task->name.append(L".dds");
        task->texture = texture;
        task->flag = flag;
        task->res = resource;
        Multithreading::ThreadManager::Get()->QueueTask(task, 0);
        map[lowered] = task;
    }
    return texture;
}
