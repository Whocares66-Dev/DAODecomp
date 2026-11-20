namespace std { class wstring { public: wstring(const char*); ~wstring(); int pad[7]; }; }
class Message { public: virtual void GetType(); virtual void Clone(); virtual void InitType(); virtual void vf0C(); virtual ~Message(); };
namespace std { template<class A, class B> struct pair { A first; B second; ~pair() { if (second) delete second; } }; }
class Messages { public: static std::pair<void*, Message*> FromCallbackText(const std::wstring&); static bool Send(void*,void*); };
class GuiFSCommand { public: static void SendMessage(int, const char*); };
// FUNCTION: 0x0051B5E0
void GuiFSCommand::SendMessage(int unused, const char* text) {
    std::pair<void*, Message*> m = Messages::FromCallbackText(text); if (m.first && m.second) Messages::Send(m.second, m.first);
}
