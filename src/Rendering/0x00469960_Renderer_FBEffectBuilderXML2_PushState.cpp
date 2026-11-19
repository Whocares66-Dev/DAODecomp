namespace std {
template<class T>
struct list {
    int pad[5];
    void push_back(const T& value);
};
}

namespace Renderer {
class FBEffectBuilderXML2 {
public:
    int pad0[3];
    int stateValue;
    std::list<int> items;
    int counter;
    void PushState(int state);
};
}

// FUNCTION: 0x00469960
void Renderer::FBEffectBuilderXML2::PushState(int state) {
    stateValue = state;
    items.push_back(state);
    counter = counter + 1;
}
