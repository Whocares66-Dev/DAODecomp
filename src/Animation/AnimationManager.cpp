// The original translation unit of the object 0x0080E280..0x00810D60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include <limits>
#include "Animation/AnimationManager.h"
#include "AnimationEvent.h"
#include "Animation/AnimationTree.h"
#include "Animation/AnimationTreeBuilder.h"
#include "Animation/ModelAnimation.h"
#include "Gff4/ImageView.h"
#include "Gff4/Field.h"
#include "Multithreading/ScopedLock.h"
#include "Clip.h"
#include "Math/Matrix4x4fArray.h"
#include "Renderer/SubmissionQueueProgram.h"

// GOG calls push_back (0x0054B3E0), the event cursor constructor (0x005389F0) and
// size (0x007B51E0) out of line.
template __declspec(noinline) void std::list<void *>::push_back(void *const &);
template __declspec(noinline) std::pair<std::list<void *>::iterator, bool>::pair();
template __declspec(noinline) std::list<void *>::size_type std::list<void *>::size() const;

// FUNCTION: 0x0080E280
void Animation::AnimationManager::Update(double now)
{
    double dt = now - this->lastTime;
    if (!(dt < 0.1f))
    {
        dt = 0.1f;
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

static __forceinline unsigned int ReadDwordAt(Gff4::StructReader *reader, int index, unsigned int def)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->GetFieldByIndex(index);
    return reader->ReadDword(field, &def);
}

// FUNCTION: 0x0080E360
unsigned int Clip::EventKey::GetId()
{
    return ReadDwordAt(this, 1, 0);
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

// The file header stores the byte offset from the start of the image to the data block.
static __forceinline char *ImageData(Gff4::FileHeader *header)
{
    unsigned int offset = header->dataOffset;
    return reinterpret_cast<char *>(header) + offset;
}

static __forceinline Gff4::ListReader ReadListById(Gff4::StructReader *sr, unsigned int fieldId)
{
    Gff4::Field *field = FindField(*sr, fieldId);
    if (field != 0)
    {
        int offset;
        memcpy(&offset, sr->dataPtr + field->offset, sizeof(offset));
        if (offset != -1)
        {
            const unsigned int type = static_cast<unsigned short>(field->typeWord);
            char *listData = ImageData(sr->image) + offset;
            Gff4::ListReader list(0, sr->image, sr->imageSize, type);
            list.base = listData;
            return list;
        }
    }
    return Gff4::ListReader(0, 0, 0, 0xffffffff);
}

static __forceinline double ReadDoubleAt(Gff4::StructReader *reader, int index, double def)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->GetFieldByIndex(index);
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
        unsigned int size = res.Size();
        Gff4::ImageView image(res.Data(), size);
        if (image.IsValid())
        {
            Gff4::StructReader element(0, 0, 0);
            Gff4::StructReader root;
            image.GetRootStructReader(&root);
            list = ReadListById(&root, 0xfb4);
            if (list.first != 0)
            {
                for (unsigned int i = 0; i < Gff4::ListCount(list); ++i)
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

// WStringMap exposes const handles. SynchSafePointer::Get reads its target through a non-const member.
template <class T>
static __forceinline void AddMemoryFootprint(const Multithreading::SynchSafePointer<T> &handle, int *a, int *b)
{
    if (handle.IsValid())
        const_cast<Multithreading::SynchSafePointer<T> &>(handle).Get()->GetMemoryFootprint(a, b);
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
            AddMemoryFootprint(trees.Value(it), a, b);
        }
    }

    {
        WStringMap<Multithreading::SynchSafePointer<ModelAnimation> >::Iterator it;
        for (animations.Begin(it); it.valid; animations.Next(it))
        {
            AddMemoryFootprint(animations.Value(it), a, b);
        }
    }

    if (unk90 != 0)
    {
        unk90->GetMemoryFootprint(&subA, &subB);
        *a += subA;
        *b += subB;
    }

    *a += listA0.size() * sizeof(void *);
    *a += listB0.size() * sizeof(void *);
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

static __forceinline const char *ResolveClipList(Gff4::StructReader &reader, const Gff4::Field *field)
{
    if (field)
    {
        unsigned int offset;
        memcpy(&offset, reader.dataPtr + field->offset, sizeof(offset));
        if (offset != ~0u)
        {
            return ImageData(reader.image) + offset;
        }
    }
    return 0;
}

static __forceinline const wchar_t *GffString(const char *base, int offset)
{
    // A GFF4 string stores its length before the UTF-16 characters.
    return Gff4::StructReader::ListPointer::EntriesAt<wchar_t>(base, offset);
}

// FUNCTION: 0x0080ECF0
bool Animation::AnimationManager::ListTreeClips(const ECBase::ECString &treeName,
                                                ECBase::ECDynArray<ECBase::ECString> *nodeNames,
                                                ECBase::ECDynArray<ECBase::ECString> *clipNames)
{
    ECBase::ECDynArray<ECBase::ECString> &nodes = *nodeNames;
    ECBase::ECDynArray<ECBase::ECString> &clips = *clipNames;
    bool result = false;
    void *converted = 0;
    unsigned int convertedSize = 0;
    Gff4::ImageView image;
    Gff4::StructReader root;
    Gff4::ImageView imageWords;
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
                image.data = static_cast<Gff4::FileHeader *>(converted);
                image.size = convertedSize;
                bool valid = written && image.IsValid();
                if (!valid)
                {
                    if (converted)
                        ::operator delete(converted);
                    return false;
                }
            }
            else
            {
                return false;
            }
        }
        image.GetRootStructReader(&root);
        const char *strings = ImageData(root.GetQword_0x0(&imageWords)->data);
        typedef Gff4::StructReader::ListPointer ListPointer;
        const char *list = ResolveClipList(root, FindField(root, 0xfb5));
        const AnimationTree::Node *treeNodes = ListPointer::EntriesAt<AnimationTree::Node>(list, 0);
        unsigned int count = list ? *ListPointer::HeaderAt(list, 0) : 0;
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
void Animation::AnimationManager::TakeEventsFor(int owner, ECBase::ECDynArray<AnimationEvent *> &out,
                                                unsigned char which)
{
    Multithreading::ScopedLock lock(&mutexE0, true);
    ECBase::ECList<void *>::Cursor found;
    ECBase::ECList<void *>::Cursor key;
    Core::ListQueue<void *> *list = (which & 1) ? &listA0 : &listB0;
    AnimationEvent *event = static_cast<AnimationEvent *>(*list->GetFirst(&found));
    while (found.second == true)
    {
        if (event != 0 && event->owner == static_cast<unsigned int>(owner))
        {
            key.second = found.second;
            key.first = found.first;
            void *next = *list->GetNext_0xC(&found);
            out.push_back(event);
            list->erase(&key);
            event = static_cast<AnimationEvent *>(next);
        }
        else
        {
            event = static_cast<AnimationEvent *>(*list->GetNext_0xC(&found));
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
        if (out.IsValid())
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
        if (out.IsValid())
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
    if (local.IsValid())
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
    if (tree.IsValid())
        return tree;
    Resources res = Resources::Find(name, DAT_00AF046C);
    if (res.resource)
    {
        Gff4::ImageView image;
        unsigned int size = res.Size();
        image = Gff4::ImageView(res.Data(), size);
        if (image.IsValid())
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
                if (view.IsValid())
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
    if (tree.IsValid())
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
    if (!h.IsValid())
    {
        h = LoadAnimation(name);
    }
    if (h.IsValid())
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
    if (!local.IsValid())
    {
        local = this->LoadAnimation(clipName);
    }
    if (local.IsValid())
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
    if (!h.IsValid())
    {
        h = this->LoadAnimation(clipName);
    }
    if (h.IsValid())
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
inline void Animation::AnimationManager::SetPaused(unsigned char paused)
{
    this->paused = paused;
}

// FUNCTION: 0x00810310
inline void Animation::AnimationManager::SetTimeScale(double scale)
{
    timeScale = scale;
}

// FUNCTION: 0x00810320
inline double Animation::AnimationManager::GetTime(bool game)
{
    if (game)
    {
        return gameTime;
    }
    return pauseIndependentTime;
}

// FUNCTION: 0x00810340
inline double Animation::AnimationManager::GetFrameDelta(bool game)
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

// FUNCTION: 0x00810B50
inline void Animation::AnimationManager::RegisterAnimation(HandleArgument<ModelAnimation> clip,
                                                           const ECBase::ECString &name)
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
inline void Animation::AnimationManager::RegisterTree(HandleArgument<AnimationTree> tree, const ECBase::ECString &name)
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

float DAT_00c39594 = std::numeric_limits<float>::infinity();
double DAT_00c39598 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x00AD3630 `dynamic initializer for 'DAT_00c39594''
// FUNCTION: 0x00AD3640 `dynamic initializer for 'DAT_00c39598''

// FUNCTION: 0x00AD8950 `Animation::AnimationManager::FindTree'::`2'::`dynamic atexit destructor for 's_keyString''
// FUNCTION: 0x00AD8960 `Animation::AnimationManager::FindAnimation'::`2'::`dynamic atexit destructor for 's_keyString''
