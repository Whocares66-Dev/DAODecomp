namespace Renderer {
struct CameraDistanceGreater {
    char unused;
};

class ISubmissionOperation {
public:
    virtual ~ISubmissionOperation();
    virtual void Execute();
    virtual void ExecuteOnObject();
    virtual void Get();

    int unk4;
    void** unk8;
};

class SODistanceSort : public ISubmissionOperation {
public:
    void SortFarthestFirst(CameraDistanceGreater& pred);
};
}

void __cdecl _invalid_parameter_noinfo();
void __cdecl _Sort(void** first, void** last, int ideal, Renderer::CameraDistanceGreater pred);

// FUNCTION: 0x00472060
void Renderer::SODistanceSort::SortFarthestFirst(CameraDistanceGreater& pred)
{
    void** last = unk8;
    if ((void**)unk4 > last) {
        _invalid_parameter_noinfo();
    }
    void** first = (void**)unk4;
    if (first > unk8) {
        _invalid_parameter_noinfo();
    }
    CameraDistanceGreater tmp = pred;
    _Sort(first, last, (int)((char*)last - (char*)first) >> 2, tmp);
}
