namespace std
{
class wstring
{
  public:
    int pad0;
    wchar_t buf[8];
    int len;
    unsigned int cap;
    unsigned int FUN_004C1090(const wchar_t *s, unsigned int pos);
    unsigned int FUN_004C10F0(const wchar_t *s, unsigned int pos);
    wstring substr(unsigned int pos, unsigned int count);
    ~wstring();
};
} // namespace std

namespace SmartData
{
class TokenEntry
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual int Slot19();
};

class TokenManager
{
  public:
    static TokenManager *Get();
    TokenEntry *Find(const std::wstring *name, void *hint);
};
} // namespace SmartData

class Message;
namespace std
{
template <class A, class B> struct pair
{
    A first;
    B second;
    pair(A a, B b) : first(a), second(b)
    {
    }
    ~pair();
};
} // namespace std

class Messages
{
  public:
    static void *FromText(void *text);
    static std::pair<void *, Message *> FromCallbackText(std::wstring *param_2);
};

// FUNCTION: 0x00524BE0
std::pair<void *, Message *> Messages::FromCallbackText(std::wstring *param_2)
{
    std::wstring head = param_2->substr(0, param_2->FUN_004C1090(L" ", 0));
    unsigned int dot = head.FUN_004C10F0(L".", 0xffffffff);
    std::wstring name = head.substr(0, dot);
    std::wstring rest = param_2->substr(dot + 1, 0xffffffff);
    SmartData::TokenEntry *e = SmartData::TokenManager::Get()->Find(&name, 0);
    if (e)
    {
        void *c = (void *)e->Slot19();
        if (c)
        {
            Message *r = (Message *)Messages::FromText(&rest);
            if (r)
                return std::pair<void *, Message *>(c, r);
        }
    }
    return std::pair<void *, Message *>(0, 0);
}
