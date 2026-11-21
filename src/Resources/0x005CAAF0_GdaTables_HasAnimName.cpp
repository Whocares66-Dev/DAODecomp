void __cdecl _invalid_parameter_noinfo();

namespace Input { struct BindingList; }

namespace stdext {
template<class K, class V> struct hash_map {
    struct Iter { void* node; int value; };
    void lower_bound(Iter* out, const K* key);
};
}

extern int DAT_00C3271C;
extern int DAT_00C32718;
extern int DAT_00C32714;

class GdaTables {
public:
    static stdext::hash_map<int, Input::BindingList> s_animNameById;
    static int HasAnimName(int animId);
};

__forceinline int HasKey(int key)
{
    if (DAT_00C3271C != 0) {
        int saved = DAT_00C32718;
        stdext::hash_map<int, Input::BindingList>::Iter it;
        GdaTables::s_animNameById.lower_bound(&it, &key);
        if (it.node == 0 || it.node != (void*)&DAT_00C32714) {
            _invalid_parameter_noinfo();
        }
        if (it.value != saved) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x005CAAF0
int GdaTables::HasAnimName(int animId)
{
    return HasKey(animId);
}

