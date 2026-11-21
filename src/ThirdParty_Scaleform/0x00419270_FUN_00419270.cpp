// Writes a pixel in the selected format when its coordinates are in bounds.
struct GImageBase { int format; unsigned width, height; int pitch; unsigned char* data; void FUN_00419270(unsigned x, unsigned y, unsigned color); };
// FUNCTION: 0x00419270
void GImageBase::FUN_00419270(unsigned x, unsigned y, unsigned color)
{
    if (x < this->width && y < this->height && this->format < 10) {
        unsigned char* p = this->data + this->pitch * y;
        switch (this->format) {
        case 1: ((unsigned*)p)[x] = color; break;
        case 2: { unsigned char (*q)[3] = (unsigned char (*)[3])p; q[x][0] = (unsigned char)color; q[x][1] = (unsigned char)(color >> 8); q[x][2] = (unsigned char)(color >> 16); } break;
        case 9: p[x] = (unsigned char)(color >> 24); break;
        case 8: p[x] = (unsigned char)color; break;
        }
    }
}


