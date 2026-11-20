// Stand-ins for the game's TinyXML types.
extern int DAT_00B39A68[];
const char* FUN_008DE820(const char* p, char* _value, int* length, int encoding);

// Decodes a character or entity and returns the next input position.
// FUNCTION: 0x008DEE00
const char* FUN_008DEE00(const char* p, char* _value, int* length, int encoding)
{
	if (encoding == 1)
		*length = DAT_00B39A68[(unsigned char)*p];
	else
		*length = 1;

	if (*length == 1)
	{
		if (*p == '&')
			return FUN_008DE820(p, _value, length, encoding);
		*_value = *p;
		return p + 1;
	}
	else if (*length)
	{
		for (int i = 0; p[i] && i < *length; ++i)
			_value[i] = p[i];
		return p + (*length);
	}
	return 0;
}

