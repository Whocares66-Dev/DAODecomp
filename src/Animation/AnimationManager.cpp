// The original translation unit of the object 0x0080E280..0x00810D60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include <limits>
#include "MapWithDescriptor.h"
#include "LocString.h"
#include "Animation/AnimationManager.h"
#include "AnimationEvent.h"
#include "Animation/AnimationTree.h"
#include "Animation/AnimationTreeBuilder.h"
#include "Animation/ModelAnimation.h"
#include "Gff4/ImageView.h"
#include "Gff4/Field.h"
#include "Gff4/StructReader.h"
#include "Multithreading/ScopedLock.h"
#include "Resources.h"
#include "XMLParser2/IXMLParser.h"
#include <new>
#include "Gff4/ListReader.h"
#include <string.h>
#include "Clip.h"
#include "Gff4/TemplateView.h"
#include "Graphics/ISceneSubManager.h"
#include "Animation/AnimSceneManagerDefault.h"
#include "Graphics/ISceneInstance.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/EmitterManager.h"

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
template __declspec(noinline) void std::list<void *>::push_back(void *const &);

namespace XMLParser2
{
IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);

void __cdecl DestroyXMLParser(IXMLParser *parser);

} // namespace XMLParser2

extern const unsigned int DAT_00AF046C;

template __declspec(noinline) std::pair<std::list<void *>::iterator, bool>::pair();

// FUNCTION: 0x0080E280
void Animation::AnimationManager::Update(double now)
{
    double dt = now - this->lastTime;
    if (!(dt < 0.10000000149011612))
    {
        dt = 0.10000000149011612;
    }
    this->pauseIndependentFrameDelta = dt;
    this->pauseIndependentFrameDelta *= this->timeScale;
    this->pauseIndependentTime += this->pauseIndependentFrameDelta;
    if (this->paused != 0)
    {
        this->gameFrameDelta = 0;
        this->lastTime = now;
        return;
    }
    this->gameFrameDelta = this->pauseIndependentFrameDelta;
    this->gameTime += this->pauseIndependentFrameDelta;
    this->lastTime = now;
}

// FUNCTION: 0x0080E2E0
void Animation::AnimationManager::FlushCache()
{
    PurgeReleased();
}

// FUNCTION: 0x0080E2F0
template <> void Core::ListQueue<void *>::DeleteAll() throw()
{
    for (iterator it = begin(); it != end(); ++it)
    {
        void *p = *it;
        if (p)
            ::operator delete(p);
    }
    clear();
}

// FUNCTION: 0x0080E360
unsigned int Clip::EventKey::GetId()
{
    Gff4::TemplateView view;
    unsigned int defaultValue = 0;
    unsigned int *field = static_cast<unsigned int *>(GetTemplateView(&view)->GetFieldByIndex(1));
    return ReadDword(field, &defaultValue);
}

// FUNCTION: 0x0080E3A0
void Animation::AnimationManager::ClearEvents(unsigned char which)
{
    Multithreading::ScopedLock lock(&mutexE0, true);
    Core::ListQueue<void *> *p = &listA0;
    if ((which & 1) == 0)
    {
        p = &listB0;
    }
    if (!p->empty())
    {
        p->DeleteAll();
    }
}

static __forceinline Gff4::ListReader ReadListById(Gff4::StructReader *sr, unsigned int fieldId)
{
    Gff4::TemplateView view;
    Gff4::Field *field = sr->GetTemplateView(&view)->FindFieldById(fieldId);
    if (field != 0)
    {
        int offset;
        memcpy(&offset, sr->dataPtr + field->offset, sizeof(offset));
        if (offset != -1)
        {
            const unsigned int type = static_cast<unsigned short>(field->typeWord);
            const unsigned int imageAddress = reinterpret_cast<unsigned int>(sr->image);
            const unsigned int listAddress = sr->image->dataBase + imageAddress + offset;
            return Gff4::ListReader(listAddress, imageAddress, sr->imageSize, type);
        }
    }
    return Gff4::ListReader(0, 0, 0, 0xffffffff);
}

static __forceinline unsigned int ReadDwordAt(Gff4::StructReader *reader, int index, unsigned int def)
{
    Gff4::TemplateView view;
    void *field = reader->GetTemplateView(&view)->GetFieldByIndex(index);
    return reader->ReadDword(field, &def);
}

static __forceinline double ReadDoubleAt(Gff4::StructReader *reader, int index, double def)
{
    Gff4::TemplateView view;
    void *field = reader->GetTemplateView(&view)->GetFieldByIndex(index);
    def = reader->ReadDouble(field, &def);
    return def;
}

// FUNCTION: 0x0080E3F0
double Animation::AnimationManager::GetEventTime(const ECBase::ECString &clipName, int eventId)
{
    Gff4::ListReader list(0, 0, 0, 0);
    Resources res;
    unsigned int extension = clipName.find_last_of(L".", ECBase::ECString::npos);
    ECBase::ECString evtName = clipName.CheckedSubstring(0, extension) + L".evt";
    res = Resources::Find(evtName, DAT_00AF046C);
    if (res.resource != 0)
    {
        unsigned int size = static_cast<unsigned int>(res.Size());
        Gff4::ImageView image(res.Data(), size);
        if (image.IsValid())
        {
            Gff4::StructReader element(0, 0, 0);
            Gff4::StructReader root;
            image.GetRootStructReader(&root);
            list = ReadListById(&root, 0xfb4);
            if (list.first != 0)
            {
                for (unsigned int i = 0; i < (list.first ? *list.first : 0); ++i)
                {
                    element = list.GetStructElement(i);
                    if (ReadDwordAt(&element, 1, 0) == static_cast<unsigned int>(eventId))
                    {
                        return ReadDoubleAt(&element, 0, 0.0);
                    }
                }
            }
        }
    }
    return -1.0;
}

template <class T> static __forceinline typename std::list<T>::size_type CallListSize(const std::list<T> *v)
{
    __pragma(inline_depth(0)) typename std::list<T>::size_type n = v->size();
    __pragma(inline_depth(255)) return n;
}

// FUNCTION: 0x0080E6E0
void Animation::AnimationManager::GetMemoryFootprint(int *a, int *b)
{
    int subA, subB;
    *a = 0;
    *b = 0;
    *a += sizeof(*this);

    {
        WStringMap<Multithreading::SynchSafePointer<AnimationTree> >::Iterator it;
        for (trees.Begin(it); it.valid; trees.Next(it))
        {
            const Multithreading::SynchSafePointer<AnimationTree> &h = trees.Value(it);
            if (h.target != 0)
            {
                const_cast<Multithreading::SynchSafePointer<AnimationTree> &>(h).Get()->GetMemoryFootprint(
                    reinterpret_cast<unsigned int *>(a), reinterpret_cast<unsigned int *>(b));
            }
        }
    }

    {
        WStringMap<Multithreading::SynchSafePointer<ModelAnimation> >::Iterator it;
        for (animations.Begin(it); it.valid; animations.Next(it))
        {
            const Multithreading::SynchSafePointer<ModelAnimation> &h = animations.Value(it);
            if (h.target != 0)
            {
                const_cast<Multithreading::SynchSafePointer<ModelAnimation> &>(h).Get()->GetMemoryFootprint(a, b);
            }
        }
    }

    if (unk90 != 0)
    {
        unk90->GetMemoryFootprint(&subA, &subB);
        *a += subA;
        *b += subB;
    }

    *a += static_cast<int>(CallListSize(&listA0)) * 4;
    int prev = *a;
    *a = prev + static_cast<int>(CallListSize(&listB0)) * 4;
}

// FUNCTION: 0x0080E8C0
void *Animation::AnimationManager::PopEvent(unsigned char which)
{
    Multithreading::ScopedLock lock(&mutexE0, true);
    void *result = 0;
    Core::ListQueue<void *> *p = &listA0;
    if ((which & 1) == 0)
    {
        p = &listB0;
    }
    if (!p->empty())
    {
        result = p->PopFront();
    }
    return result;
}

// Same-unit visible COMDAT body (0x00A38EA0): VC8's register allocator relies
// on seeing that HasGff4Header preserves ecx/edx and does not write through
// image when coalescing converted into esi across the call.
inline __declspec(noinline) int Gff4::StructReader::HasGff4Header() const
{
    unsigned int *p = reinterpret_cast<unsigned int *>(image);
    return p != 0 && imageSize > 0x1c && p[0] == 0x20464647 && p[1] == 0x302e3456;
}

static __forceinline const char *ImageData(const Gff4::ImageHeader *header)
{
    const char *bytes = reinterpret_cast<const char *>(header);
    unsigned int offset = header->dataBase;
    return bytes + offset;
}

static __forceinline const unsigned int *ResolveClipList(Gff4::StructReader &reader, const Gff4::Field *field)
{
    if (field)
    {
        int fieldOffset = field->offset;
        const char *fields = reader.dataPtr;
        unsigned int offset = *reinterpret_cast<const unsigned int *>(fields + fieldOffset);
        if (offset != ~0u)
        {
            return reinterpret_cast<const unsigned int *>(ImageData(reader.image) + offset);
        }
    }
    return 0;
}

static __forceinline const unsigned int *ReadClipList(Gff4::StructReader &reader, Gff4::TemplateView &view)
{
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(0xfb5);
    return ResolveClipList(reader, field);
}

static __forceinline const wchar_t *GffString(const char *base, int offset)
{
    return reinterpret_cast<const wchar_t *>(base + offset + sizeof(unsigned int));
}

static __forceinline bool SetConvertedImage(Gff4::ImageView &image, void *data, unsigned int size, bool written)
{
    image.data = data;
    image.size = size;
    if (written && static_cast<unsigned char>(reinterpret_cast<const Gff4::StructReader &>(image).HasGff4Header()))
        return true;
    if (data)
        ::operator delete(data);
    return false;
}

// FUNCTION: 0x0080ECF0
bool Animation::AnimationManager::ListTreeClips(const ECBase::ECString &treeName, void *nodeNames, void *clipNames)
{
    typedef ECBase::ECDynArray<ECBase::ECString> Names;
    Names &nodes = *static_cast<Names *>(nodeNames);
    Names &clips = *static_cast<Names *>(clipNames);
    bool result = false;
    void *converted = 0;
    unsigned int convertedSize = 0;
    Gff4::ImageView image;
    Gff4::StructReader root;
    unsigned int imageWords[2];
    Gff4::TemplateView view;
    Resources resource = Resources::Find(treeName, DAT_00AF046C);
    if (resource.resource)
    {
        unsigned int size = resource.Size();
        image = Gff4::ImageView(resource.Data(), size);
        if (!image.IsValid())
        {
            XMLParser2::IXMLParser *parser = XMLParser2::CreateXMLParser(resource.Data(), resource.Size());
            AnimationTreeBuilder builder(parser);
            result = parser->Parse();
            XMLParser2::DestroyXMLParser(parser);
            if (result)
            {
                builder.AnimationTreeBuilder::LinkParents();
                bool written = builder.WriteGff(&converted, &convertedSize, 0x20204350) != 0;
                if (!SetConvertedImage(image, converted, convertedSize, written))
                    return false;
            }
            else
            {
                return false;
            }
        }
        image.GetRootStructReader(&root);
        unsigned int dataOffset = 0;
        Gff4::ImageHeader *header = reinterpret_cast<Gff4::ImageHeader *>(*root.GetQword_0x0(imageWords));
        dataOffset = header->dataBase;
        const char *strings = reinterpret_cast<const char *>(header) + dataOffset;
        const unsigned int *list = ReadClipList(root, view);
        const AnimationTree::Node *treeNodes = reinterpret_cast<const AnimationTree::Node *>(list + 1);
        unsigned int count = list ? *list : 0;
        for (unsigned int i = 0; i < count; ++i)
        {
            if (treeNodes[i].clipOffset != -1)
            {
                clips.push_back(GffString(strings, treeNodes[i].clipOffset));
                nodes.push_back(GffString(strings, treeNodes[i].nameOffset));
            }
        }
        result = true;
        if (converted)
            ::operator delete(converted);
    }
    return result;
}

// FUNCTION: 0x0080EFF0
void Animation::AnimationManager::AddEvent(void *event, unsigned char targets)
{
    if (event != 0)
    {
        Multithreading::ScopedLock lock(&mutexE0, true);
        if ((targets & 1) != 0)
        {
            listA0.push_back(event);
        }
        if ((targets & 2) != 0)
        {
            listB0.push_back(event);
        }
    }
}

// FUNCTION: 0x0080F160
void Animation::AnimationManager::PurgeReleased()
{
    Multithreading::ScopedLock lock(&mutexC0, false);
    lock.Lock(-1);
    {
        typedef WStringMap<Multithreading::SynchSafePointer<ModelAnimation> > Cache;
        Cache::Map &entries = animations.map;
        unsigned int count = entries.size();
        Cache::FindResult current;
        if (count != 0)
        {
            current.it = entries.begin();
            current.found = true;
            do
            {
                const Multithreading::SynchSafePointer<ModelAnimation> &value =
                    current.found ? current.it->second : animations.defaultValue;
                Cache::FindResult previous;
                previous.it = current.it;
                previous.found = current.found;
                if (current.found)
                {
                    ++current.it;
                    if (current.it == entries.end())
                        current.found = false;
                }
                if (!value.IsValid() && previous.found)
                    entries.erase(previous.it);
            } while (current.found);
        }
    }
    {
        typedef WStringMap<Multithreading::SynchSafePointer<AnimationTree> > Cache;
        Cache::Map &entries = trees.map;
        Cache::FindResult current;
        if (!entries.empty())
        {
            current.it = entries.begin();
            current.found = true;
            do
            {
                const Multithreading::SynchSafePointer<AnimationTree> &value =
                    current.found ? current.it->second : trees.defaultValue;
                Cache::FindResult previous;
                previous.it = current.it;
                previous.found = current.found;
                if (current.found)
                {
                    ++current.it;
                    if (current.it == entries.end())
                        current.found = false;
                }
                if (!value.IsValid() && previous.found)
                    entries.erase(previous.it);
            } while (current.found);
        }
    }
    lock.Unlock();
}

// FUNCTION: 0x0080F380
void Animation::AnimationManager::TakeEventsFor(int owner, ECBase::ECDynArray<AnimationEvent *> &out, void *which)
{
    Multithreading::ScopedLock lock(&mutexE0, true);
    ECBase::ECList<void *>::Cursor found;
    ECBase::ECList<void *>::Cursor key;
    unsigned int eraseResult[3];
    Core::ListQueue<void *> *list = ((unsigned int)which & 1) ? &listA0 : &listB0;
    which = *list->GetFirst(&found);
    while (found.second == true)
    {
        if (which != 0 && ((AnimationEvent *)which)->ownerId == owner)
        {
            key.second = found.second;
            key.first = found.first;
            void *next = *list->GetNext_0xC(&found);
            out.push_back(reinterpret_cast<AnimationEvent *const &>(which));
            list->erase(&key);
            which = next;
        }
        else
        {
            which = *list->GetNext_0xC(&found);
        }
    }
}

// FUNCTION: 0x0080F4A0
Multithreading::SynchSafePointer<Animation::ModelAnimation> Animation::AnimationManager::LoadAnimation(
    const ECBase::ECString &name)
{
    Resources animRes = Resources::Find(name, DAT_00AF046C);
    if (animRes.resource == 0)
    {
        return Multithreading::SynchSafePointer<ModelAnimation>(0);
    }
    else
    {
        Multithreading::SynchSafePointer<ModelAnimation> result(0);
        unsigned pos = name.find_last_of(L".", 0xffffffff);
        ECBase::ECString evtName = name.CheckedSubstring(0, pos) + L".evt";
        Resources evtRes = Resources::Find(evtName, DAT_00AF046C);
        result = new ModelAnimation(&animRes, &evtRes);
        HandleArgument<ModelAnimation> arg;
        arg.handle = &result;
        this->RegisterAnimation(arg, name);
        return result;
    }
}

// FUNCTION: 0x0080F650
Multithreading::SynchSafePointer<Animation::AnimationTree> Animation::AnimationManager::FindTree(
    const ECBase::ECString &name)
{
    Multithreading::ScopedLock lock(&mutexC0, false);
    lock.Lock(-1);
    static ECBase::ECString s_keyString;
    name.ToLowerAscii(s_keyString);
    Multithreading::SynchSafePointer<AnimationTree> out(0);
    WStringMap<Multithreading::SynchSafePointer<AnimationTree> >::FindResult r = trees.Find(s_keyString);
    if (r.found)
    {
        const Multithreading::SynchSafePointer<AnimationTree> &v = r.it->second;
        out = v;
        if (out.target != 0)
            out.MakeStrong();
    }
    lock.Unlock();
    return out;
}

// FUNCTION: 0x0080F780
Multithreading::SynchSafePointer<Animation::ModelAnimation> Animation::AnimationManager::FindAnimation(
    const ECBase::ECString &name)
{
    Multithreading::ScopedLock lock(&mutexC0, false);
    lock.Lock(-1);
    static ECBase::ECString s_keyString;
    name.ToLowerAscii(s_keyString);
    Multithreading::SynchSafePointer<ModelAnimation> out(0);
    WStringMap<Multithreading::SynchSafePointer<ModelAnimation> >::FindResult r = animations.Find(s_keyString);
    if (r.found)
    {
        const Multithreading::SynchSafePointer<ModelAnimation> &v = r.it->second;
        out = v;
        if (out.target != 0)
            out.MakeStrong();
    }
    lock.Unlock();
    return out;
}

// FUNCTION: 0x0080F8B0
Multithreading::SynchSafePointer<Animation::ModelAnimation> Animation::AnimationManager::GetAnimation(
    const ECBase::ECString &name)
{
    Multithreading::SynchSafePointer<ModelAnimation> local = this->FindAnimation(name);
    if (local.target != 0)
    {
        return local;
    }
    return this->LoadAnimation(name);
}

// FUNCTION: 0x0080F980
Multithreading::SynchSafePointer<Animation::AnimationTree> Animation::AnimationManager::GetTree(
    const ECBase::ECString &name)
{
    Multithreading::SynchSafePointer<AnimationTree> tree = FindTree(name);
    if (tree.target)
        return tree;
    Resources res = Resources::Find(name, DAT_00AF046C);
    if (res.resource)
    {
        Gff4::ImageView image;
        unsigned int size = res.Size();
        image.data = res.Data();
        image.size = size;
        if (image.data && image.size > 0x1c && *(unsigned int *)image.data == 0x20464647 &&
            ((unsigned int *)image.data)[1] == 0x302e3456)
        {
            Gff4::StructReader sr;
            image.GetRootStructReader(&sr);
            AnimationTree *t = new AnimationTree(&sr, res);
            tree = t;
        }
        else
        {
            XMLParser2::IXMLParser *parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
            AnimationTreeBuilder builder(parser);
            if (parser->Parse())
            {
                builder.AnimationTreeBuilder::LinkParents();
                void *outData = 0;
                unsigned int outSize = 0;
                builder.WriteGff(&outData, &outSize, 0x20204350);
                Gff4::ImageView view(outData, outSize);
                if (static_cast<unsigned char>(reinterpret_cast<Gff4::StructReader &>(view).HasGff4Header()))
                {
                    Gff4::StructReader reader;
                    view.GetRootStructReader(&reader);
                    AnimationTree *t = new AnimationTree(&reader, outData);
                    tree = t;
                }
            }
            XMLParser2::DestroyXMLParser(parser);
        }
    }
    if (tree.target)
    {
        HandleArgument<AnimationTree> handle = {&tree};
        RegisterTree(handle, name);
    }
    return tree;
}

// FUNCTION: 0x0080FC50
Multithreading::SynchSafePointer<Animation::AnimationTree> Animation::AnimationManager::CreateTreeFromXml(
    void *xml, unsigned int size)
{
    Multithreading::SynchSafePointer<AnimationTree> result(0);
    XMLParser2::IXMLParser *parser = XMLParser2::CreateXMLParser(xml, size);
    AnimationTreeBuilder builder(parser);
    if (parser->Parse())
    {
        builder.AnimationTreeBuilder::LinkParents();
        void *data = 0;
        unsigned int length = 0;
        builder.WriteGff(&data, &length, 0x20204350);
        Gff4::ImageView view(data, length);
        if (view.IsValid())
        {
            Gff4::StructReader reader;
            view.GetRootStructReader(&reader);
            AnimationTree *tree = new AnimationTree(&reader, data);
            result = tree;
        }
    }
    XMLParser2::DestroyXMLParser(parser);
    return result;
}

// FUNCTION: 0x0080FDF0
float Animation::AnimationManager::GetAnimationLength(const ECBase::ECString &name)
{
    float result = -1.0f;
    Multithreading::SynchSafePointer<ModelAnimation> h = FindAnimation(name);
    if (h.target == 0)
    {
        h = LoadAnimation(name);
    }
    if (h.target != 0)
    {
        Animation::ModelAnimation *m = h.Get();
        m->Load();
        result = m->clipLength;
    }
    return result;
}

// FUNCTION: 0x0080FEC0
unsigned char Animation::AnimationManager::IsAdditive(const ECBase::ECString &clipName)
{
    Multithreading::SynchSafePointer<ModelAnimation> local = this->FindAnimation(clipName);
    if (local.target == 0)
    {
        local = this->LoadAnimation(clipName);
    }
    if (local.target != 0)
    {
        Animation::ModelAnimation *m = local.Get();
        m->Load();
        return m->isAdditive;
    }
    return 0;
}

// FUNCTION: 0x0080FFA0
unsigned char Animation::AnimationManager::IsOverride(const ECBase::ECString &clipName)
{
    Multithreading::SynchSafePointer<ModelAnimation> h = this->FindAnimation(clipName);
    if (h.target == 0)
    {
        h = this->LoadAnimation(clipName);
    }
    if (h.target != 0)
    {
        Animation::ModelAnimation *m = h.Get();
        m->Load();
        return m->isOverride;
    }
    return 0;
}

// FUNCTION: 0x008100C0 WStringMap<Multithreading::SynchSafePointer<?>>::WStringMap

// FUNCTION: 0x00810210
Animation::AnimationManager::AnimationManager()
    : animations(Multithreading::SynchSafePointer<ModelAnimation>(0)),
      trees(Multithreading::SynchSafePointer<AnimationTree>(0)), unk90(0), listA0(0), listB0(0), mutexC0(true, 6),
      mutexE0(true, 6)
{
    pauseIndependentTime = 0.0;
    paused = 0;
    gameTime = 0.0;
    lastTime = 0.0;
    timeScale = 1.0;
}

// FUNCTION: 0x00810300
void Animation::AnimationManager::SetPaused(unsigned char paused)
{
    this->paused = paused;
}

// FUNCTION: 0x00810310
void Animation::AnimationManager::SetTimeScale(double scale)
{
    timeScale = scale;
}

// FUNCTION: 0x00810320
double Animation::AnimationManager::GetTime(bool game)
{
    if (game)
    {
        return gameTime;
    }
    return pauseIndependentTime;
}

// FUNCTION: 0x00810340
double Animation::AnimationManager::GetFrameDelta(bool game)
{
    if (game)
        return gameFrameDelta;
    return pauseIndependentFrameDelta;
}

// FUNCTION: 0x00810360
Animation::AnimationManager::~AnimationManager()
{
    delete unk90;
    FlushCache();
}

// FUNCTION: 0x008107F0
Animation::AnimationManager *Animation::AnimationManager::Get()
{
    static Animation::AnimationManager s_instance;
    return &s_instance;
}

// FUNCTION: 0x00810A60 std::map<ECBase::ECString,Multithreading::SynchSafePointer<Animation::AnimationTree>>::operator[]
template class std::map<ECBase::ECString, Multithreading::SynchSafePointer<Animation::AnimationTree> >;

// FUNCTION: 0x00810B50
void Animation::AnimationManager::RegisterAnimation(HandleArgument<ModelAnimation> clip, const ECBase::ECString &name)
{
    Multithreading::ScopedLock lock(&this->mutexC0, false);
    lock.Lock(-1);
    ECBase::ECString s;
    name.ToLowerAscii(s);
    Multithreading::SynchSafePointer<ModelAnimation> &slot = this->animations.map[s];
    clip.AssignTo(slot);
    this->animations.map[s].MakeWeak();
    lock.Unlock();
}

// FUNCTION: 0x00810C40
void Animation::AnimationManager::RegisterTree(HandleArgument<AnimationTree> tree, const ECBase::ECString &name)
{
    Multithreading::ScopedLock lock(&this->mutexC0, false);
    lock.Lock(-1);
    ECBase::ECString s;
    name.ToLowerAscii(s);
    Multithreading::SynchSafePointer<AnimationTree> &slot = this->trees.map[s];
    tree.AssignTo(slot);
    this->trees.map[s].MakeWeak();
    lock.Unlock();
}

// Globals the exe builds at start-up: named by address, no code of ours reads them yet. Where a line says so, the unit
// is not proven. reads them yet.
MapWithDescriptor DAT_00c38f74((LocString())); // unit not proven: placed by tu_map object range

MapWithDescriptor DAT_00c38fac((LocString())); // unit not proven: placed by tu_map object range

MapWithDescriptor DAT_00c38fe4((LocString())); // unit not proven: placed by tu_map object range

MapWithDescriptor DAT_00c3901c((LocString())); // unit not proven: placed by tu_map object range

// From src/Rendering/0x00810D30_Graphics_ISceneSubManager_OnObjectEvent.cpp
// FUNCTION: 0x00810D30
void Graphics::ISceneSubManager::OnObjectEvent(void *object, int kind)
{
    switch (kind)
    {
    case 1:
        RemoveObject(object);
        break;
    case 2:
        AddObject(object);
        break;
    }
}

#pragma bss_seg(push, ".bss$inf1")
static float DAT_00c39594 = std::numeric_limits<float>::infinity();
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$inf2")
static double DAT_00c39598 = std::numeric_limits<double>::infinity();
#pragma bss_seg(pop)

// FUNCTION: 0x00AD3630 `dynamic initializer for 'DAT_00c39594''
// FUNCTION: 0x00AD3640 `dynamic initializer for 'DAT_00c39598''

// FUNCTION: 0x00AD8950 `Animation::AnimationManager::FindTree'::`2'::`dynamic atexit destructor for 's_keyString''
// FUNCTION: 0x00AD8960 `Animation::AnimationManager::FindAnimation'::`2'::`dynamic atexit destructor for 's_keyString''
