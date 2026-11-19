// Candidate for 0x00469470 Renderer::EclipseUmbraServices::error.

#include <stddef.h>

size_t _mbstowcs(wchar_t* dest, const char* src, size_t count);

namespace Renderer {
class EclipseUmbraServices {
public:
    virtual ~EclipseUmbraServices();
    virtual void error(char* message);
};
}

// FUNCTION: 0x00469470
void Renderer::EclipseUmbraServices::error(char* message)
{
    wchar_t buf[256];
    _mbstowcs(buf, message, 0xff);
}
