class type_info {
public:
    virtual ~type_info();
    static void __cdecl _Type_info_dtor(void* self);
};

type_info::~type_info() {
    _Type_info_dtor(this);
}

// FUNCTION: 0x008E0DCB type_info::~type_info
