namespace std {
template<class T> class vector {
public:
    vector(unsigned int n = 0);
    vector(const vector& o);
    ~vector();
    void push_back(const T& v);
};
}

class DefaultSet {
public:
    int* Begin(void* it);
    int* Next(void* it);
};

class CCCreature {
public:
    int IsHostileTo(int otherId);
};

class SetIter {
public:
    int a;
    int b;
    unsigned char c;
};

class ScriptBackend {
public:
    int pad0[0xc18 / 4];
    DefaultSet set;
    std::vector<void*> ForScript_GetPerceivedCreatureList(int mode);
};

// FUNCTION: 0x006B3330
std::vector<void*> ScriptBackend::ForScript_GetPerceivedCreatureList(int mode)
{
    std::vector<void*> result;
    SetIter it;
    it.a = 0;
    it.b = 0;
    it.c = 0;
    void* id = (void*)*set.Begin(&it);
    while (it.c != 0) {
        if (mode == 1) {
            if (reinterpret_cast<CCCreature*>(this)->IsHostileTo((int)id) == 1) {
                result.push_back(id);
            }
        }
        else if (mode == 0) {
            result.push_back(id);
        }
        id = (void*)*set.Next(&it);
    }
    return result;
}
