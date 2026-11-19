namespace std {
class wstring {
public:
	wstring();
	wstring(const wstring& source);
	~wstring();
	int pad[7];
};
}

namespace InputMapper {
class Entry {
public:
	Entry(unsigned int w, unsigned int s, std::wstring t, bool ignore);
	unsigned int word;
	unsigned int state;
	std::wstring text;
	bool ignoreModifiers;
};
}

// FUNCTION: 0x0087B630
InputMapper::Entry::Entry(unsigned int w, unsigned int s, std::wstring t, bool ignore)
	: word(w), state(s), text(t), ignoreModifiers(ignore)
{
}
