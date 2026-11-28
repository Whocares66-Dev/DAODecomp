namespace std
{
template <class T> struct vector
{
    void push_back(const T &);
};
} // namespace std
class AlertTypeSetter
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void SetType(int);
};
class Alert
{
  public:
    Alert();
    int pad0[0x58 / 4];
    AlertTypeSetter typeSetter;
    int pad1[(0x100 - 0x5c) / 4];
    AlertTypeSetter setter2;
    int pad2[(0x128 - 0x104) / 4];
    AlertTypeSetter setter3;
    int pad3[(0x180 - 0x12c) / 4];
};
class NotifList
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void Refresh();
    std::vector<Alert *> *GetAddress_0xC();
};
class Notifications
{
  public:
    int pad0[0x84 / 4];
    NotifList uberAlerts;
    void ForScript_ShowAreaUnlockedNotification(int a, int b);
    __forceinline void SetupAndPush(Alert *__restrict alert, Alert *p, int a, int b)
    {
        alert->typeSetter.SetType(10);
        alert->setter2.SetType(a);
        alert->setter3.SetType(b);
        uberAlerts.GetAddress_0xC()->push_back(p);
        uberAlerts.Refresh();
    }
};
// FUNCTION: 0x00629360
void Notifications::ForScript_ShowAreaUnlockedNotification(int a, int b)
{
    Alert *__restrict alert = new Alert();
    SetupAndPush(alert, alert, a, b);
}
