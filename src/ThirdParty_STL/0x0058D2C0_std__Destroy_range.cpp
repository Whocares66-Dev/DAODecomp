namespace std { struct wstring { int data[7]; ~wstring(); }; }
namespace GraphicsStructures {
struct ClothAttachment {
    int pad0[2];
    std::wstring name;
    int data[7];
};
}
namespace std {
template<class T> void __stdcall _Destroy_range(T first, T last) {
    for (; first != last; first = (T)((char*)first + 0x38))
        ((GraphicsStructures::ClothAttachment*)first)->name.~wstring();
}
}
// FUNCTION: 0x0058D2C0 std::_Destroy_range<GraphicsStructures::ClothAttachment*>
template void __stdcall std::_Destroy_range<GraphicsStructures::ClothAttachment*>(GraphicsStructures::ClothAttachment*, GraphicsStructures::ClothAttachment*);
