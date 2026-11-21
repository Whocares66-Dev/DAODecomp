class GuiMovie;
struct GFxValue { unsigned type; __forceinline unsigned GetType() const { return type; } };
class Message {
public:
    virtual void GetType();
    virtual void Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
};
namespace std {
    template<class A, class B> struct pair {
        A first;
        B second;
        ~pair() { if (second) delete second; }
    };
}
class Messages {
public:
    static bool Send(void*, void*);
};
class GuiExternal {
public:
    static std::pair<void*, Message*> BuildSendMessage(const GFxValue*, unsigned);
    static void SendMessage(GuiMovie*, const GFxValue*, unsigned);
};
// FUNCTION: 0x0051C800
void GuiExternal::SendMessage(GuiMovie* movie, const GFxValue* args, unsigned count)
{
    if (count > 0) {
        if (args->GetType() == 4) {
            std::pair<void*, Message*> h = BuildSendMessage(args, count);
            if (h.first && h.second) Messages::Send(h.second, h.first);
        }
    }
}
