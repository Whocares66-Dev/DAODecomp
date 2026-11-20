namespace DADM {
class MessageEntry;
}

namespace ScriptVariableNames {
class Entry;
}

namespace std {
template<class T> class vector;
template<> class vector<ScriptVariableNames::Entry*> {
public:
    static ScriptVariableNames::Entry* s_default;
};
}

ScriptVariableNames::Entry* std::vector<ScriptVariableNames::Entry*>::s_default;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
};

template<> class ECDynArray<DADM::MessageEntry*> {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    DADM::MessageEntry*& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    void* At(unsigned int index);
    DADM::MessageEntry** first;
    DADM::MessageEntry** last;
};
}

// FUNCTION: 0x004C03C0
void* ECBase::ECDynArray<DADM::MessageEntry*>::At(unsigned int index)
{
    if (index < size()) {
        return &(*this)[index];
    }
    return &std::vector<ScriptVariableNames::Entry*>::s_default;
}
