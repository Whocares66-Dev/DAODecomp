class GraphicsStructures {
public:
    unsigned int PackColorARGB();

    float position[3];
    float texcoord[4];
};

// FUNCTION: 0x00555C40
unsigned int GraphicsStructures::PackColorARGB()
{
    unsigned int a = (unsigned int)(texcoord[0] * 255.0);
    unsigned int r = (unsigned int)(position[0] * 255.0);
    unsigned int g = (unsigned int)(position[1] * 255.0);
    unsigned int b = (unsigned int)(position[2] * 255.0);
    return (((((a << 8) | r) << 8) | g) << 8) | b;
}
