// Candidate for 0x00AD94C0 AnimBaseWield_LoadWeapon_MeshList_atexit. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T>
struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void* first;
    void* last;
    void* end;
};
}

namespace AnimBaseWield {
struct LoadWeapon {
    static std::vector<void*> s_meshList;
};
}

// FUNCTION: 0x00AD94C0
void AnimBaseWield_LoadWeapon_MeshList_atexit(void)
{
    typedef std::vector<void*> MeshList;
    AnimBaseWield::LoadWeapon::s_meshList.~MeshList();
}
