namespace std {
class wstring { public: ~wstring(); int data[7]; };
template<class T> class vector { public: int data[4]; ~vector(); };
}
namespace GUI {
class PrintToLogWindowMessage : public std::wstring {
public:
    std::vector<std::wstring> first;
    std::vector<std::wstring> second;
    ~PrintToLogWindowMessage();
};
}
// FUNCTION: 0x007D51A0
GUI::PrintToLogWindowMessage::~PrintToLogWindowMessage() {}
