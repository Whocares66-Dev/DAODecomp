#include <list>
#include <map>
#include <vector>
#include "InputMapper.h"



extern InputMapper* g_inputMapper;

// FUNCTION: 0x0087D320
InputMapper* InputMapper::Get()
{
    if (g_inputMapper == 0) {
        g_inputMapper = new InputMapper();
    }
    return g_inputMapper;
}
