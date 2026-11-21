namespace std { class wstring { public: wstring(const char*); ~wstring(); int pad[7]; }; }
class Message { public: virtual void GetType(); virtual void Clone(); virtual void InitType(); virtual void vf0C(); virtual ~Message(); };
namespace std { template<class A, class B> struct pair { A first; B second; ~pair() { if (second) delete second; } }; template<class T> class deque { public: void push_back(const T&); }; }
class Messages { public: typedef std::pair<void*, Message*> PostedMessage; static PostedMessage FromCallbackText(const std::wstring&); };
class MessageRegistry { public: static MessageRegistry* Get(); };
class GuiFSCommand { public: static void PostMessage(int, const char*); };
// FUNCTION: 0x0051B680
void GuiFSCommand::PostMessage(int unused, const char* text) {
    Messages::PostedMessage m = Messages::FromCallbackText(text);
    reinterpret_cast<std::deque<Messages::PostedMessage>*>(MessageRegistry::Get())->push_back(m);
}


