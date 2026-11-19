namespace std {
template<class A, class B>
struct pair {
    int pad[3];
    pair();
};
}

namespace Core {
template<class T>
class ECStack {
public:
    T* Top(std::pair<int, int>* where);
};

template<class T>
class ListQueue : public ECStack<T> {
public:
    int unk0;
    int unk4;
    int size;
    int unk1C;
    int unk20;
    int PopBack();
};
}

namespace Renderer {
class FBEffectBuilderXML2 {
public:
    int pad0[3];
    int stateValue;
    Core::ListQueue<int> queue;
    int counter;
    int PopState();
};
}

// FUNCTION: 0x004698F0
int Renderer::FBEffectBuilderXML2::PopState() {
    counter = counter - 1;
    if (queue.size != 0) {
        int v = queue.PopBack();
        std::pair<int, int> local;
        int* p = queue.Top(&local);
        stateValue = *p;
        return v;
    }
    return 10;
}
