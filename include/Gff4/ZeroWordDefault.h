#pragma once

namespace Gff4
{
// Some GOG readers pass one zero word for a required field, even for a
// string or timestamp. CCPlayer::CreateHero passes its address at 0x0069D96E
// and clears that word at 0x0069D978. This is only usable when the field
// exists. GetStringById copies an entire ECString on a miss (0x004799C9),
// reading beyond the word. Use a complete default for optional fields.
// Pass the result directly to the getter so the temporary stays alive.
template <class T> inline const T &ZeroWordDefault(const unsigned int &word = 0)
{
    return reinterpret_cast<const T &>(word);
}
} // namespace Gff4
