template<typename T>
struct bounds
{
	static const std::size_t value = 0;
};


template<typename T, std::size_t N>
struct bounds<T[N]>
{
	static const std::size_t value = N;
};


template<typename T>
struct type_descriptor
{
	std::ostream & print(std::ostream & out) const
	{

		if (std::is_volatile<T>::value) {
			typedef typename std::remove_volatile<T>::type newtype;
			out << type_descriptor<newtype>() << " volatile";
		} else if (std::is_const<T>::value) {
			typedef typename std::remove_const<T>::type newtype;
			out << type_descriptor<newtype>() << " const";
		} else if (std::is_pointer<T>::value) {
			typedef typename std::remove_pointer<T>::type newtype;
			out << type_descriptor<newtype>() << " *";
		} else if (std::is_reference<T>::value) {
			typedef typename std::remove_reference<T>::type newtype;
			out << type_descriptor<newtype>() << " &";
		} else if (std::is_array<T>::value) {
			typedef typename std::remove_extent<T>::type newtype;
			out << type_descriptor<newtype>() << " [" << bounds<T>::value << "]";
		} else if (std::is_same<long, T>::value) {
			out << "long";
		} else if (std::is_same<int, T>::value) {
			out << "int";
		} else if (std::is_same<short, T>::value) {
			out << "short";
		} else if (std::is_same<char, T>::value) {
			out << "char";
		} else {
			out << "unknown";
		}


		return out;
	}
};


template<typename T>
std::ostream & operator<< (std::ostream & out, const type_descriptor<T> & desc)
{
	return desc.print(out);
}


int main()
{
	std::cout << type_descriptor<int>() << "\n"
		<< type_descriptor<char *>() << "\n"
		<< type_descriptor<long const * &>() << "\n"
		<< type_descriptor<short[10]>() << "\n"
		<< type_descriptor<volatile int>() << "\n";


	return 0;
}
