extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace std {
template<class T> class vector {
public:
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& operator[](unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + pos);
    }
    T& AtOrDefault(unsigned int pos) {
        if (pos < size()) {
            return (*this)[pos];
        }
        return s_default;
    }
    static T s_default;
    void* _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};
}

namespace Renderer {

class FrameBufferStage;

class FrameBufferEffect {
public:
    void* GetStage(unsigned int index);
private:
    int pad0[9];
    std::vector<FrameBufferStage*> stages;
};

}

// FUNCTION: 0x0045F500
void* Renderer::FrameBufferEffect::GetStage(unsigned int index) {
    if (index < stages.size()) {
        return stages.AtOrDefault(index);
    }
    return 0;
}
