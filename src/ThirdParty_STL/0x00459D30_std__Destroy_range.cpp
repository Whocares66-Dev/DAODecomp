namespace std { struct wstring { int data[7]; ~wstring(); }; }
namespace Renderer { struct ShaderParameter { std::wstring name; int data[9]; }; }
namespace std {
template<class T> void __stdcall _Destroy_range(T* first, T* last) {
    for (; first != last; first = (T*)((char*)first + 0x40)) first->name.~wstring();
}
}
// FUNCTION: 0x00459D30 std::_Destroy_range<Renderer::ShaderParameter *>
template void std::_Destroy_range<Renderer::ShaderParameter>(Renderer::ShaderParameter*, Renderer::ShaderParameter*);

