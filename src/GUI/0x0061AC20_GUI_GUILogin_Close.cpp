
#define wstring MessageWideString
#include "BuyDownloadMessage.h" // Preserve the consolidated message layout.
#undef wstring

#define __forceinline __declspec(noinline) inline
#include "ECBase/ECString.h"
#undef __forceinline

typedef ECBase::ECString LoginString;

class Stub
{
  public:
    ECBase::ECString *GetAddress_0xC();
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void Slot21(ECBase::ECString *s);
    int pad[9];
};

class OnlineFeatures
{
  public:
    char pad0[0xde];
    unsigned char flagDE;
    char pad1[0x6d24 - 0xdf];
    void *ptr6d24;
};

#include "EclipseGame.h"

namespace Messages
{
bool Send(void *param_1, void *param_2);
}

namespace GUI
{
class GUIScene
{
  public:
    void Close();
    char padGS[0x2e0];
};

class GUILogin : public GUIScene
{
  public:
    Stub stub2e0;
    bool flag308;
    void Close();
};
} // namespace GUI

struct DownloadMessageStorage
{
    __declspec(align(4)) char bytes[sizeof(BuyDownloadMessage)];
};
__forceinline void *operator new(unsigned int, DownloadMessageStorage &storage)
{
    return storage.bytes;
}

class LoginDownloadMessage
{
  public:
    __forceinline LoginDownloadMessage()
    {
        new (storage) BuyDownloadMessage;
    }
    __forceinline ~LoginDownloadMessage()
    {
        get().BuyDownloadMessage::~BuyDownloadMessage();
    }
    __forceinline BuyDownloadMessage &get()
    {
        return *reinterpret_cast<BuyDownloadMessage *>(storage.bytes);
    }

  private:
    DownloadMessageStorage storage;
};

__forceinline void AssignLoginName(ECBase::ECString &dest, const ECBase::ECString &src)
{
    ECBase::ECString &(ECBase::ECString::*assign)(const ECBase::ECString &) = &ECBase::ECString::operator=;
    (dest.*assign)(src);
}
struct LoginEmptyStorage
{
    int bytes[sizeof(ECBase::ECString) / sizeof(int)];
};
__forceinline void *operator new(unsigned int, LoginEmptyStorage &storage)
{
    return storage.bytes;
}
class LoginEmptyString
{
  public:
    __forceinline LoginEmptyString()
    {
        new (storage) ECBase::ECString(L"");
    }
    __forceinline ~LoginEmptyString()
    {
        reinterpret_cast<ECBase::ECString &>(get()).ECBase::ECString::~ECString();
    }
    __forceinline ECBase::ECString &get()
    {
        return *reinterpret_cast<ECBase::ECString *>(storage.bytes);
    }

  private:
    LoginEmptyStorage storage;
};

// FUNCTION: 0x0061AC20
void GUI::GUILogin::Close()
{
    GUIScene::Close();
    if (((int *)stub2e0.GetAddress_0xC())[5] != 0)
    {
        if (EclipseGame::Get() != 0 && EclipseGame::Get()->GetOnlineFeatures()->flagDE != 0)
        {
            OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
            void *p = features->ptr6d24;
            if (p != 0)
            {
                LoginDownloadMessage message;
                BuyDownloadMessage &msg = message.get();
                AssignLoginName(reinterpret_cast<LoginString &>(msg.name), *stub2e0.GetAddress_0xC());
                Messages::Send(&msg, p);
            }
        }
        if (!flag308)
        {
            LoginEmptyString tmp;
            stub2e0.Slot21(&tmp.get());
        }
    }
}
