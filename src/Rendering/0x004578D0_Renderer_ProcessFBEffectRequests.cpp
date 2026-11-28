#include <windows.h>
#include <string>
template <> std::basic_string<wchar_t>::basic_string();
template <> std::basic_string<wchar_t>::~basic_string();
template <> std::basic_string<wchar_t> &std::basic_string<wchar_t>::operator=(const std::basic_string<wchar_t> &);
void _invalid_parameter_noinfo();

namespace std
{

template <class T> class vector
{
  public:
    int unk0;
    T *first;
    T *last;
    T *end;
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
    int size();
    void push_back(wstring *s);
    unsigned int _Size() const
    {
        return first == 0 ? 0 : (unsigned int)((T *)last - (T *)first);
    }
    T &operator[](unsigned int i)
    {
        if (!(i < _Size()))
            _invalid_parameter_noinfo();
        return ((T *)first)[i];
    }
    T &atOrDefault(unsigned int i)
    {
        if (i < _Size())
            return (*this)[i];
        return s_default;
    }
    static T s_default;
};
template <> class vector<wstring>
{
  public:
    int unk0;
    wstring *first;
    wstring *last;
    wstring *end;
    void push_back(wstring *s);
};
} // namespace std

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    int unk0;
    void **first;
    void **last;
    void RemoveAt(unsigned int index);
};
} // namespace ECBase

namespace Renderer
{
class FrameBufferEffect;
struct FBEffectRequest
{
    FrameBufferEffect *owner;
    std::wstring file;   // +4
    std::wstring effect; // +0x20
    __forceinline ~FBEffectRequest()
    {
    }
};

bool __cdecl IsFBEffectFileLoaded(std::wstring *name);
void __cdecl ApplyFBEffectRequestToLoaded(FBEffectRequest *request);
int __cdecl LoadFrameBufferEffects(std::wstring *fileName, std::vector<FrameBufferEffect *> *effectsOut);
void __cdecl MergeLoadedFBEffects(FBEffectRequest *request, std::vector<FrameBufferEffect *> *effects);

extern std::vector<FBEffectRequest *> *s_pendingFBEffectRequests;
void ProcessFBEffectRequests();
} // namespace Renderer

// FUNCTION: 0x004578D0
void Renderer::ProcessFBEffectRequests()
{
    static std::vector<std::wstring> s_loadedFBEffectFileNames;
    if (s_pendingFBEffectRequests->first != 0)
    {
        int cnt = ((int)s_pendingFBEffectRequests->last - (int)s_pendingFBEffectRequests->first) >> 2;
        if (cnt != 0)
        {
            std::wstring name;
            std::vector<FrameBufferEffect *> effects(0);
            std::vector<FBEffectRequest *> *pending = s_pendingFBEffectRequests;
            s_pendingFBEffectRequests = new std::vector<FBEffectRequest *>(0);
            int n = pending->_Size();
            int index = n - 1;
            while (index >= 0)
            {
                FBEffectRequest *request = pending->atOrDefault(index);
                ((ECBase::ECDynArray<unsigned int> *)pending)->RemoveAt(index);
                name = request->file;
                if (!IsFBEffectFileLoaded(&name))
                {
                    s_loadedFBEffectFileNames.push_back(&name);
                    LoadFrameBufferEffects(&name, &effects);
                    MergeLoadedFBEffects(request, &effects);
                }
                else
                {
                    ApplyFBEffectRequestToLoaded(request);
                }
                index = pending->size() - 1;
                delete request;
            }
            pending->_Tidy();
            ::operator delete(pending);
        }
    }
}
