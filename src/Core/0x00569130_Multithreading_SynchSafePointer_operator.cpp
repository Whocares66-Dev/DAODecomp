namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
	bool operator==(const SynchSafePointer& other) const;
	void* target;
};
}

// FUNCTION: 0x00569130
bool Multithreading::SynchSafePointer<int>::operator==(const SynchSafePointer& other) const {
	return target == other.target;
}
