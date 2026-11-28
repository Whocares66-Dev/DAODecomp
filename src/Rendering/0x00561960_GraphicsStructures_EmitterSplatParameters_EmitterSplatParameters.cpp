// Candidate for 0x00561960
// GraphicsStructures::EmitterSplatParameters::~EmitterSplatParameters.

namespace std
{
class wstring
{
  public:
    int pad[6];
    ~wstring();
};

template <class T> class vector
{
  public:
    int pad[3];
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
};
} // namespace std

namespace GraphicsStructures
{
class EmitterSplatParameters
{
  public:
    int pad0[10];      // 0x00..0x27
    std::wstring name; // 0x28
    int pad1[(0x44 - 0x28 - 24) / 4];
    std::vector<void *> list; // 0x44
    ~EmitterSplatParameters();
};
} // namespace GraphicsStructures

// FUNCTION: 0x00561960
GraphicsStructures::EmitterSplatParameters::~EmitterSplatParameters()
{
}
