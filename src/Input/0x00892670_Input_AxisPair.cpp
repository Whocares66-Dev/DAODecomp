#include "Input.h"
#include "InputModes.h"
#include "Input/StateAnswer.h"
#include "Input/DeviceStates.h"

// the exe calls the binding list's front out of line (0x00697BF0)
namespace std { template<> unsigned int& list<unsigned int>::front(); }

// FUNCTION: 0x00892670
int* Input::AxisPair(int* out, int* key)
{
    int* k = key;
    if (((InputModes*)InputModes::Get())->AllowsInput((unsigned int*)k)) {
        BindingList* lst = &map[*k];
        unsigned int idx = static_cast<volatile unsigned int&>(lst->front());
        InputBinding* b;
        b = (InputBinding*)&bindings[idx];
        if (*b->FirstKey((int*)&key) != 0) {
            if (*b->SecondKey((int*)&key) != 0) {
                StateAnswer a;
                StateAnswer c;
                ((DeviceStates*)DeviceStates::Get())->GetInputState((unsigned*)b->FirstKey((int*)&key), &a);
                ((DeviceStates*)DeviceStates::Get())->GetInputState((unsigned*)b->SecondKey((int*)&key), &c);
                int hi = c.AsInt();
                out[0] = a.AsInt();
                out[1] = hi;
                return out;
            }
        }
    }
    out[1] = 0;
    out[0] = 0;
    return out;
}
