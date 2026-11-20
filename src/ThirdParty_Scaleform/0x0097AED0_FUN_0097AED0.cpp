class GFxImageFileKeyInterface {
public:
    static int __stdcall vfunction7(void* p);
};
// FUNCTION: 0x0097AED0
int __stdcall GFxImageFileKeyInterface::vfunction7(void* p) {
    return *reinterpret_cast<int*>(*reinterpret_cast<int*>(static_cast<char*>(p) + 0x18) + 0x18) + 0x0C;
}
