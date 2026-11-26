#include "InputMapper/KeyWord.h"  // verified class header (tools/adopt.py)
#include "InputMapper/Entry.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "InputWord.h"

namespace InputMapper {
class InputMapper {
public:
    static KeyWord __cdecl MergeEvent(const unsigned& word, const unsigned& state);
    int IsKeyValidForEntry(unsigned index, unsigned* key);
    void* receiver;
    ECBase::ECDynArray<Entry> texts;
};
}

int InputWord::GetCode()
{
    return unk0;
}

unsigned InputWord::GetState() const
{
    return word & 0xF0000;
}

namespace InputCode {
int __cdecl IsMouseButton(unsigned code)
{
    if (code != 12 && code != 13 && code != 14 && code != 15 &&
        code != 16 && code != 17 && code != 18 && code != 19)
        return 0;
    return 1;
}
}

namespace InputMapper {
    KeyWord __cdecl MergeEvent(const unsigned* keyWord, const unsigned* volatile event);
}

namespace {
const unsigned DeviceMask = 0xF0000000;
const unsigned Keyboard = 0x10000000;
const unsigned Mouse = 0x20000000;
const unsigned Axis = 0x30000000;
const unsigned Gamepad = 0x40000000;

const unsigned Release = 0x10000;
const unsigned Press = 0x20000;
const unsigned DoubleClick = 0x30000;
const unsigned MouseMove = 0x40000;
const unsigned Wheel = 0x50000;

const int MouseX = 20;
const int MouseY = 21;
const int WheelUp = 22;
const int WheelDown = 23;
}

// From src/Input/0x0087B970_InputMapper_IsKeyValidForEntry.cpp
// FUNCTION: 0x0087B970
int InputMapper::InputMapper::IsKeyValidForEntry(unsigned index, unsigned* key) {
    Entry& entry = *texts.GetOrDefault(index);
    if (*key != 0) {
        unsigned state = entry.state;
        unsigned zero[2] = {0, 0};
        if (!(*reinterpret_cast<KeyWord*>(zero) != reinterpret_cast<const unsigned*>(&MergeEvent(*key, state)))) return 0;
    }
    return 1;
}

// From src/Input/0x008807E0_InputMapper_MergeEvent.cpp
// FUNCTION: 0x008807E0
InputMapper::KeyWord __cdecl InputMapper::MergeEvent(const unsigned* keyWord, const unsigned* volatile event)
{
    InputWord converted;
    unsigned convertedState;
    const unsigned& first = *keyWord;
    if (!first)
        return KeyWord(&first, event);

    const unsigned& second = *event;
    InputWord* key = (InputWord*)&first;
    const InputWord& source = *reinterpret_cast<const InputWord*>(&second);
    unsigned keyDevice = first & DeviceMask;
    unsigned eventDevice = second & DeviceMask;
    if (keyDevice == eventDevice) {
        if (eventDevice == Keyboard)
            return KeyWord(&first, &second);
        if ((second & DeviceMask) == Mouse) {
            unsigned state = source.GetState();
            if (state == Release || state == Press || state == DoubleClick) {
                if (static_cast<unsigned char>(InputCode::IsMouseButton(key->GetCode())))
                    return KeyWord(&first, &second);
                if (state == Press && (key->GetCode() == WheelUp || key->GetCode() == WheelDown)) {
                    convertedState = Wheel;
                    converted.SetMouse(&convertedState);
                    return KeyWord(&first, &converted.value);
                }
            } else if (state == MouseMove) {
                if (key->GetCode() == MouseX || key->GetCode() == MouseY)
                    return KeyWord(&first, &second);
            } else if (state == Wheel) {
                if (key->GetCode() == WheelUp || key->GetCode() == WheelDown)
                    return KeyWord(&first, &second);
                if (static_cast<unsigned char>(InputCode::IsMouseButton(key->GetCode()))) {
                    convertedState = Press;
                    converted.SetMouse(&convertedState);
                    return KeyWord(&first, &converted.value);
                }
            }
        }
        if ((second & DeviceMask) == Axis)
            return KeyWord(&first, &second);
        if ((second & DeviceMask) == Gamepad) {
            int code = key->GetCode();
            if (code == 0  || code == 1  || code == 2  || code == 3  ||
                code == 4  || code == 5  || code == 6  || code == 7  ||
                code == 8  || code == 9  || code == 10 || code == 11 ||
                code == 12 || code == 13 || code == 14 || code == 15 ||
                code == 16 || code == 17 || code == 18 || code == 19 ||
                code == 20 || code == 21 || code == 22 || code == 23 ||
                code == 24 || code == 25 || code == 26 || code == 27 ||
                code == 28 || code == 29 || code == 30 || code == 31)
                return KeyWord(&first, &second);
        }
    } else if (keyDevice == Keyboard && eventDevice == Mouse) {
        if (source.GetState() == Press) {
            convertedState = Press;
            converted.SetKeyboard(&convertedState);
            return KeyWord(&first, &converted.value);
        }
        if (source.GetState() == Release) {
            convertedState = Release;
            converted.SetKeyboard(&convertedState);
            return KeyWord(&first, &converted.value);
        }
        if (source.GetState() == Wheel) {
            convertedState = Press;
            converted.SetKeyboard(&convertedState);
            return KeyWord(&first, &converted.value);
        }
    } else if (keyDevice == Mouse && eventDevice == Keyboard) {
        if (static_cast<unsigned char>(InputCode::IsMouseButton(key->GetCode()))) {
            if (source.GetState() == Press) {
                convertedState = Press;
                converted.SetMouse(&convertedState);
                return KeyWord(&first, &converted.value);
            }
            if (source.GetState() == Release) {
                convertedState = Release;
                converted.SetMouse(&convertedState);
                return KeyWord(&first, &converted.value);
            }
        } else if ((key->GetCode() == WheelUp || key->GetCode() == WheelDown) && source.GetState() == Press) {
            convertedState = Wheel;
            converted.SetMouse(&convertedState);
            return KeyWord(&first, &converted.value);
        }
    }
    return KeyWord();
}
