// Candidate for 0x006C37A0 CameraRig::IsFadedObject. Check: python tools/daocheck.py <this file>

void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class K, class V>
struct map {
    int* head;
    int* root;
    char pad[0x14 - 8];
    int* find(void* out, K key);
};
}

class CameraRig {
public:
    char pad0[0xa8];
    std::map<unsigned int, float> nearFadeTargets;
    bool IsFadedObject(unsigned int id);
};

// FUNCTION: 0x006C37A0
bool CameraRig::IsFadedObject(unsigned int id)
{
    int slot[2];
    int* root = nearFadeTargets.root;
    std::map<unsigned int, float>* m = &nearFadeTargets;
    int* node = m->find(slot, id);
    if ((int*)*node == 0 || (int*)*node != (int*)m) {
        _invalid_parameter_noinfo();
    }
    int r = node[1] != (int)root;
    return r != 0;
}
