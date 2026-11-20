namespace std {
struct wstring { int pad[7]; ~wstring(); };
template<class A, class B> struct pair { A first; B second; ~pair(); };
}
class InputModeGroup { public: ~InputModeGroup(); int pad[16]; };
// FUNCTION: 0x0088FD70 std::pair<std::wstring const,InputModeGroup>::~pair<std::wstring const,InputModeGroup>
std::pair<const std::wstring, InputModeGroup>::~pair() {}
