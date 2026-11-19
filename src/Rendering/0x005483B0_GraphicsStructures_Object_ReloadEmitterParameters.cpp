namespace GraphicsStructures {
class ObjectNodeEmitter {
public:
    void LoadLiveParametersFromBlueprint();
};
}

namespace std {
template<class T> struct vector {
    static T s_default;
};
}

namespace GraphicsStructures {
struct EmitterArray {
    ObjectNodeEmitter** first;
    ObjectNodeEmitter** last;
    __forceinline unsigned size() const {
        return first == 0 ? 0 : (unsigned)(((char*)last - (char*)first) >> 2);
    }
};

class Object {
public:
    void ReloadEmitterParameters();
private:
    int pad0[0x9c / 4];
    EmitterArray emitters;
};
}

// FUNCTION: 0x005483B0
void GraphicsStructures::Object::ReloadEmitterParameters()
{
    unsigned count = emitters.size();
    for (unsigned i = 0; i < count; ++i) {
        ObjectNodeEmitter** p;
        if (i < emitters.size())
            p = emitters.first + i;
        else
            p = &std::vector<ObjectNodeEmitter*>::s_default;
        (*p)->LoadLiveParametersFromBlueprint();
    }
}
