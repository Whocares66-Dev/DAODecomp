// Candidate for 0x004728D0 Renderer::SQProgramBuilderXML2::GetCurrentState.

namespace std {
template<class T> struct _Tree_iterator;
template<class A, class B> struct pair {
    pair();
    int words[3];
};
}

template<class T>
struct ECStack {
    T* Top(const void* key);
};

namespace Renderer {

class SQProgramBuilderXML2 {
public:
    int GetCurrentState();
private:
    char pad0[0x14];
    ECStack<int> stack;   // +0x14
};

}

// FUNCTION: 0x004728D0
int Renderer::SQProgramBuilderXML2::GetCurrentState()
{
    std::pair<std::_Tree_iterator<int>, bool> key;
    int* p = stack.Top(&key);
    return *p;
}
