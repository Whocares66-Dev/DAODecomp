namespace std {
template<class T> struct list {
    void clear();
};
}

struct AnimNameIter {
    void* node;
    int value;
};

struct AnimNameMap {
    void FUN_005CACE0(int key, AnimNameIter* it);
};

extern unsigned char g_animNamesLoaded;
extern std::list<int> DAT_00C32714;
extern int DAT_00C32718;
extern AnimNameMap DAT_00C32720;
extern int DAT_00C32730;
extern int DAT_00C32734;
extern std::list<char> DAT_00C32764;
extern int DAT_00C32768;
extern AnimNameMap DAT_00C32770;
extern int DAT_00C32780;
extern int DAT_00C32784;

class GdaTables {
public:
    static void ClearAnimNames(void);
};

// FUNCTION: 0x005CB690
void GdaTables::ClearAnimNames(void)
{
    int one = 1;
    if (g_animNamesLoaded == one) {
        DAT_00C32714.clear();
        int v = DAT_00C32718;
        AnimNameIter it;
        it.value = v;
        it.node = &DAT_00C32714;
        DAT_00C32720.FUN_005CACE0(9, &it);
        DAT_00C32730 = one;
        DAT_00C32734 = one;
        DAT_00C32764.clear();
        int w = DAT_00C32768;
        it.value = w;
        it.node = &DAT_00C32764;
        DAT_00C32770.FUN_005CACE0(9, &it);
        DAT_00C32780 = one;
        DAT_00C32784 = one;
        g_animNamesLoaded = 0;
    }
}
