namespace std
{
    template<class T> class vector
    {
    public:
        T* first; T* last; T* end;
        void _Tidy();
        ~vector() throw() { _Tidy(); }
    };
}
class FUN_00964E90_Base
{
public:
    int pad[0xa4 / 4];
    ~FUN_00964E90_Base();
};
// Destructor: destroys a vector member at +0xA4, then the base class.
class FUN_00964ED0 : public FUN_00964E90_Base
{
public:
    std::vector<void*> values;
    ~FUN_00964ED0();
};
// FUNCTION: 0x00964ED0
FUN_00964ED0::~FUN_00964ED0() {}
