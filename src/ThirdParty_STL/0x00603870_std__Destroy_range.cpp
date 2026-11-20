namespace W { template<class T> struct WStringMap { ~WStringMap(); }; }
namespace std {
template<class T> void __stdcall _Destroy_range(T* first, T* last) {
    for (; first != last; first = (T*)((char*)first + 0x2c)) ((W::WStringMap<void*>*)first)->~WStringMap();
}
}
namespace CCModule { struct AreaListEntry { int d[11]; }; }
// FUNCTION: 0x00603870 std::_Destroy_range<CCModule::AreaListEntry*>
template void __stdcall std::_Destroy_range<CCModule::AreaListEntry>(CCModule::AreaListEntry*, CCModule::AreaListEntry*);
