// best attempt, score 4 (0 = match), GPT-6.1 Sol (Codex): Score 4: all 582
// bytes match, no differing instruction offsets, only the 0x00649DB0 name
// fails. Breakthrough at check 29: volatile output parameter cached separately
// per stage forces output into EBX and manager into EBP, with exact 0x28 frame
// and self/other/maker slots. Splitting GetNext result, validity load, and
// cursor load plus reading validity as volatile bool gives direct BL reload and
// exact second loop; check 35 reached zero byte differences. Final check 40
// also uses genuine VC8 list/pair types, typed element/iterator pointers, and
// proven int ComesBefore with byte test, still zero byte differences. Ordinary
// local ordering, source/manager grouping, restrict, loop/goto forms, and
// callee type variants mostly stayed at 229 or worsened; pair-by-value return
// variants add a 12-byte temporary frame. NAME: 0x00649DB0 std::list<void
// *>::insert cannot be right because its matched implementation constructs
// pair<iterator,bool>, takes an optional-position pair, and ends ret 0xC; real
// VC8 list::insert has no such pair-returning optional-position overload. Do
// not fake a std member. Packet also prints only the 157-byte first range and
// mislabels the ordinary continuation as EH; daocheck correctly recognizes the
// full 582-byte match once byte differences vanish. All 582 instruction bytes
// match. The remaining checker error is the address-library name of 0x00649DB0,
// an optional-position insertion wrapper.
#include <list>
#include <utility>
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
// This unit needs the pool-backed resource name; keep its declaration local.
namespace ECResMan
{
class ResourceSource
{
  public:
    virtual ~ResourceSource();
    void AddReference();
    int ComesBefore(void *);
    ECBase::ECString name; // +0x04
    int pad20[(0x68 - 0x20) / 4];
    bool closed; // +0x68
    bool open;   // +0x69
};
} // namespace ECResMan
typedef std::pair<std::list<ECResMan::ResourceSource *>::iterator, bool> TreePair;
template <> std::pair<std::list<ECResMan::ResourceSource *>::iterator, bool>::pair();
template <> void std::list<ECResMan::ResourceSource *>::push_back(ECResMan::ResourceSource *const &);
namespace ECBase
{
template <class T> class ECList : public std::list<T>
{
  public:
    T *ListFrontOrDefault(TreePair *);
    T *GetNext_0xC(TreePair *); // 0x00649DB0 is a wrapper; the address library
                                // currently calls it std::list::insert.
    TreePair *Insert(TreePair *, const T &, const TreePair &);
    T unkC;
};
} // namespace ECBase
class Core
{
  public:
    template <class K, class V> void **MapFindValue(const K &);
    int pad[4];
};
namespace ECResMan
{
class ResMan
{
  public:
    bool Lock(char);
    bool Unlock();
    void IndexSourceByType(ResourceSource *);
    void NotifySourceListeners(int, ResourceSource *);
    bool AddSource(ECBase::ECString *, unsigned, void *, void *, ResourceSource **, void *, void *);
    int unk0;
    ECBase::ECList<ResourceSource *> list;
    int pad[(0x7c - 4 - sizeof(ECBase::ECList<ResourceSource *>)) / 4];
    Core mapStorage;
};
} // namespace ECResMan
// FUNCTION: 0x004C7EA0
bool ECResMan::ResMan::AddSource(ECBase::ECString *name, unsigned key, void *p3, void *p4,
                                 ResourceSource **volatile out, void *p6, void *p7)
{
    ResMan *owner = this;
    ResMan *self = owner;
    if (!name->size())
        return false;
    typedef ResourceSource *(__stdcall * MakerFn)(ECBase::ECString *, void *, void *, void *, void *);
    MakerFn maker = (MakerFn)*owner->mapStorage.MapFindValue<unsigned, void *>(key);
    if (!maker)
        return false;
    bool &result = *(bool *)&key;
    result = false;
    bool needMake = true;
    TreePair pr;
    ResourceSource **output = out;
    ResourceSource *source = 0;
    ResourceSource *other = source;
    if (output)
        other = source = *output;
    if (!source || source->open != 1)
    {
        if (owner->Lock(0) == true)
        {
            ResourceSource *cur = *owner->list.ListFrontOrDefault(&pr);
            while (pr.second)
            {
                if (!cur->closed && cur->name == *name)
                {
                    cur->AddReference();
                    needMake = false;
                    result = true;
                    if (output)
                        *output = cur;
                    break;
                }
                cur = *owner->list.GetNext_0xC(&pr);
            }
            self->Unlock();
            owner = self;
        }
        if (needMake == true)
            other = source = maker(name, p3, p4, p6, p7);
    }

    if (source)
    {
        if (source->open == 1)
        {
            if (owner->Lock(0) == true)
            {
                TreePair pr2;
                ResourceSource **next = owner->list.ListFrontOrDefault(&pr);
                bool valid = *(volatile bool *)&pr.second;
                ResourceSource *cur = *next;
                while (valid)
                {
                    if (!cur->closed)
                    {
                        if (cur->name == *name)
                        {
                            cur->AddReference();
                            delete source;
                            source = 0;
                            owner = self;
                            goto done;
                        }
                        if ((char)cur->ComesBefore(source))
                        {
                            pr2.first = pr.first;
                            pr2.second = valid;
                            break;
                        }
                    }
                    next = owner->list.GetNext_0xC(&pr);
                    valid = *(volatile bool *)&pr.second;
                    cur = *next;
                }
                if (pr2.second)
                    owner->list.Insert(&pr, other, pr2);
                else
                    owner->list.push_back(other);
                owner = self;
                result = true;
                owner->IndexSourceByType(source);
                ResourceSource **finishedOutput = out;
                if (finishedOutput)
                    *finishedOutput = source;
            done:
                owner->Unlock();
                owner->NotifySourceListeners(0, source);
            }
        }
        else
            delete source;
    }
    return result;
}
