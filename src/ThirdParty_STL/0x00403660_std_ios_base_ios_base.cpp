namespace std {
class ios_base {
public:

    virtual ~ios_base();
    static void __cdecl _Ios_base_dtor(void* self);
};
}

std::ios_base::~ios_base() {
    _Ios_base_dtor(this);
}

// FUNCTION: 0x00403660 std::ios_base::~ios_base
