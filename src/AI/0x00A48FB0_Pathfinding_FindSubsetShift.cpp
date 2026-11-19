class Pathfinding {
public:
    static bool __stdcall FindSubsetShift(unsigned int count, int rows, int columns, int* outShift);
};

// FUNCTION: 0x00A48FB0
bool __stdcall Pathfinding::FindSubsetShift(unsigned int count, int rows, int columns, int* outShift)
{
    if (rows != -1 && columns != -1) {
        int product = rows * columns;
        int shift = 0;
        while (true) {
            if (product == (int)count) {
                *outShift = shift;
                return true;
            }
            if (product == 0)
                break;
            shift++;
            product = ((unsigned int)rows >> shift) * ((unsigned int)columns >> shift);
        }
        return false;
    }
    return false;
}
