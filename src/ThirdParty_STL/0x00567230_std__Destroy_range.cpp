namespace std {
struct wstring { int pad[7]; ~wstring(); };
template<class T> void __stdcall _Destroy_range(T* first, T* last) {
    for (; first != last; ++first) first->~T();
}
}
namespace GraphicsStructures {
struct ModelExport {
    std::wstring name;
    int pad[3];
    ~ModelExport() {}
};
}
// FUNCTION: 0x00567230 std::_Destroy_range<GraphicsStructures::ModelExport>
template void __stdcall std::_Destroy_range<GraphicsStructures::ModelExport>(GraphicsStructures::ModelExport*, GraphicsStructures::ModelExport*);
