namespace std
{
template <class T> struct _Tree_iterator
{
    void *node;
    void *head;
};
template <class A, class B> struct pair
{
    A first;
    B second;
    pair();
};
struct wstring
{
    char pad[0x1c];
    wstring();
    wstring(const wchar_t *s);
    ~wstring();
};
} // namespace std

namespace stdext
{
template <class K, class V> class hash_map
{
  public:
    void find_pair(void *out, const std::wstring &key);

  private:
    int pad[10];
};
} // namespace stdext

namespace ECBase
{
class ECString
{
  public:
    std::wstring Right(int n);
};
template <class T> class ECList
{
  public:
    void *GetNext_0xC(void *it);
    void **ListFrontOrDefault(void *out);
};
} // namespace ECBase

namespace Multithreading
{
void Yield();
}

class String
{
  public:
    std::wstring *ToLowerAscii(std::wstring *out);
};

class Resource;
namespace ECResMan
{
class ResourceSource
{
  public:
    bool Lock(bool block);
    bool Unlock();
    virtual ~ResourceSource();
    virtual bool RequestRead(void *, unsigned, unsigned, bool) = 0;
    virtual Resource *Find(std::wstring *name);
    char pad4[0x64];
    bool closed;
};
} // namespace ECResMan

class Resource
{
  public:
    void AddReference();
    int UpdateLoadState();
    void StartLoad(int type, int arg3, bool wait);
    int pad0[7];
    ECResMan::ResourceSource *source;
};

struct FoundPair
{
    void *node;
    void *head;
    bool found;
};

void __cdecl _invalid_parameter_noinfo();

namespace ECResMan
{
class ResMan
{
  public:
    bool Lock(char tryOnly);
    bool Unlock();
    Resource *FindResource(String *name, int type, void *arg3, bool wait);

  private:
    int pad0[5];
    stdext::hash_map<std::wstring, int> typeMap;
};
} // namespace ECResMan

// FUNCTION: 0x004C5C80
Resource *ECResMan::ResMan::FindResource(String *name, int type, void *arg3, bool wait)
{
    void *arg3Copy = arg3;
    std::pair<std::_Tree_iterator<int>, bool> it;
    FoundPair fp;
    Resource *res = 0;
    std::wstring lowered;
    name->ToLowerAscii(&lowered);
    if (Lock(0))
    {
        typeMap.find_pair(&fp, ((ECBase::ECString *)&lowered)->Right(3));
        if (fp.found)
        {
            char *node = (char *)((FoundPair volatile *)&fp)->node;
            if (node == 0)
            {
                _invalid_parameter_noinfo();
            }
            void *head = fp.head;
            if (head == *(void **)(node + 4))
            {
                _invalid_parameter_noinfo();
            }
            ECBase::ECList<ECResMan::ResourceSource *> *list =
                *(ECBase::ECList<ECResMan::ResourceSource *> **)((char *)head + 0x24);
            void **front = list->ListFrontOrDefault(&it);
            ECResMan::ResourceSource *r = (ECResMan::ResourceSource *)*front;
            while (it.second)
            {
                if (!r->closed)
                {
                    res = r->Find(&lowered);
                    if (res != 0)
                    {
                        res->AddReference();
                        break;
                    }
                }
                front = (void **)list->GetNext_0xC(&it);
                r = (ECResMan::ResourceSource *)*front;
            }
        }
        Unlock();
        if (res != 0)
        {
            if (wait)
            {
                while (res->UpdateLoadState() == 1)
                {
                    Multithreading::Yield();
                }
            }
            if (res->source->Lock(false))
            {
                if (res->UpdateLoadState() == 0)
                {
                    res->StartLoad(type, (int)arg3Copy, wait);
                }
                res->source->Unlock();
            }
        }
    }
    return res;
}
