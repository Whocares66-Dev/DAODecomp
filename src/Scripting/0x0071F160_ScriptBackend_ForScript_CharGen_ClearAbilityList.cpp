namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int size();
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

void _invalid_parameter_noinfo();

class CCCreatureStats {
public:
    std::vector<unsigned int>* GetAbilityVector(unsigned int abilityType);
    void RemoveAbility(unsigned int id, unsigned int abilityType, void* name, int flag);
};

class ScriptBackend {
public:
    void ForScript_CharGen_ClearAbilityList(unsigned int param);
};

// FUNCTION: 0x0071F160
void ScriptBackend::ForScript_CharGen_ClearAbilityList(unsigned int param)
{
    unsigned int end = 0;
    unsigned int start = 0;
    if (param == 0) {
        start = 1;
        end = 5;
    } else {
        if (param < 4) {
            start = param;
            end = param + 1;
        }
    }
    CCCreatureStats* self = reinterpret_cast<CCCreatureStats*>(this);
    for (unsigned int i = start; i < end; ++i) {
        if (i != 4) {
            std::vector<unsigned int>* vec = self->GetAbilityVector(i);
            while (vec->size() > 0) {
                unsigned int* p;
                int n;
                if (vec->first == 0 || (n = ((int)vec->last - (int)vec->first) >> 2) == 0) {
                    p = &ECBase::ECDynArray<unsigned int>::s_default;
                } else {
                    if (!((unsigned int)n > 0)) {
                        _invalid_parameter_noinfo();
                    }
                    p = vec->first;
                }
                self->RemoveAbility(*p, i, 0, 1);
            }
        }
    }
}
