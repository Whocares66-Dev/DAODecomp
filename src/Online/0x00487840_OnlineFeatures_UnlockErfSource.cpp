// Unlock an ERF using its built-in obfuscated password or decoded offer text.
namespace std
{
class wstring
{
  public:
    wstring();
    wstring(const char *);
    ~wstring();
    wstring &operator=(const wstring &);
    int allocator;
    union {
        wchar_t buf[8];
        wchar_t *ptr;
    } storage;
    unsigned int size, capacity;
    wchar_t &operator[](unsigned int i)
    {
        if (i <= size)
        {
            return (capacity >= 8 ? storage.ptr : storage.buf)[i];
        }
        return (capacity >= 8 ? storage.ptr : storage.buf)[size];
    }
};
} // namespace std
namespace ECResMan
{
class ErfSource
{
  public:
    char pad[0x94];
    int id;
    bool SetKeyFromPassword(void *);
};
} // namespace ECResMan
class OfferManager
{
  public:
    bool GetDecodedOfferTextById(int, void *);
    void SetOfferSeen(int, bool);
};
class Core
{
  public:
    template <class T> int VectorIndexOf(T *);
};
namespace std
{
template <class T> class vector : public Core
{
  public:
    void push_back(const T &);
    char data[16];
};
} // namespace std
class OnlineFeatures
{
  public:
    bool UnlockErfSource(ECResMan::ErfSource *);
    char pad[0x6c90];
    std::vector<unsigned int> list;
    char pad2[0x6d1c - 0x6ca0];
    OfferManager *offerMgr;
};
// FUNCTION: 0x00487840
bool OnlineFeatures::UnlockErfSource(ECResMan::ErfSource *source)
{
    ECResMan::ErfSource *erfSource = source;
    bool result = false;
    std::wstring password;
    int id = source->id;
    switch (id)
    {
#ifdef DAO_LOCAL_DLC_KEYS
#include "local_dlc_keys.inc"
#else
    // Built-in DLC ERF obfuscated passwords are omitted from this repository.
    // Supply a gitignored local_dlc_keys.inc and compile with
    // -DDAO_LOCAL_DLC_KEYS for a byte-exact match.
    default:
        break;
#endif
    }
    if (password.size == 0)
    {
        if (offerMgr && offerMgr->GetDecodedOfferTextById(id, &password))
        {
            result = source->SetKeyFromPassword(&password);
            offerMgr->SetOfferSeen(id, result);
        }
    }
    else
    {
        for (unsigned int i = 0; i < password.size; ++i)
            password[i] = (password[i] - 'A') / 2 + '0';
        result = source->SetKeyFromPassword(&password);
        OfferManager *mgr = offerMgr;
        if (mgr != 0)
            mgr->SetOfferSeen(id, result);
    }
    if (!result && list.VectorIndexOf((unsigned int *)&erfSource) == -1)
        list.push_back((unsigned int &)erfSource);
    return result;
}
