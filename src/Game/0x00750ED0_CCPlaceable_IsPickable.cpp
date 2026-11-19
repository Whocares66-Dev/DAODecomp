// keeps its own CCPlaceable: C2065 'field_0x42C' : undeclared identifier
class CCPlaceable {
public:
    int pad0[0x42C / 4];
    unsigned char field_0x42C;
    unsigned char pad1[0x6E4 - 0x42D];
    int roomSeenState;
    int IsPickable();
};

// FUNCTION: 0x00750ED0
int CCPlaceable::IsPickable()
{
    int result = 1;
    if (field_0x42C != 0) {
        if (roomSeenState == result)
            return result;
    }
    return 0;
}
