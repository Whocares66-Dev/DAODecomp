namespace std
{
    template<class T> class vector
    {
    public:
        T* first; T* last; T* end;
        void _Tidy();
        ~vector() throw() { _Tidy(); }
    };
    class wstring { public: int data[7]; ~wstring(); };
}
class FUN_00569FE0
{
public:
    std::wstring text;
    std::vector<void*> values;
    ~FUN_00569FE0();
};
// FUNCTION: 0x00569FE0
FUN_00569FE0::~FUN_00569FE0() {}
