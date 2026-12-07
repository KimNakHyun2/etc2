#include <boost/type_traits.hpp>

//---------------------------------------------------------------------------
// is_reference meta function.
//---------------------------------------------------------------------------
//----- reference 인지 판단하기 위한 is_reference 구현.
template< class T >
struct is_reference
{
	static bool const value = false;
};

//----- reference 일 때의 특수화.
template< class T >
struct is_reference< T& >
{
	static bool const value = true;
};

//---------------------------------------------------------------------------
// add_const_ref meta function.
//---------------------------------------------------------------------------
//----- 분기 처리를 위한 add_const_ref 구현.
template< class T, bool >
struct add_const_ref_impl
{
	typedef T& type;
};

//----- add_const_ref 의 매개변수가 reference 가 아닐 때의 특수화.
template< class T >
struct add_const_ref_impl< T, false >
{
	typedef const T& type;
};

//----- add_const_ref meta function.
template< class T >
struct add_const_ref
{
	typename typedef add_const_ref_impl< T, is_reference< T >::value >::type type;
};

//---------------------------------------------------------------------------
// Program entry.
//--------------------------------------------------------------------------
int _tmain(int argc, _TCHAR* argv[])
{
	// 참조가 아니므로 const int& : false.
	std::cout << 
		( ( true == boost::is_same< int, add_const_ref< int >::type >::value ) ?
		"int == add_const_ref< int >" : "int != add_const_ref< int >" ) << std::endl;
	// 참조가 아니므로 const int& : false.
	std::cout << 
		( ( true == boost::is_same< int&, add_const_ref< int >::type >::value ) ?
		"int& == add_const_ref< int >" : "int& != add_const_ref< int >" ) << std::endl;
	// 참조가 아니므로 const int& : true.
	std::cout << 
		( ( true == boost::is_same< const int&, add_const_ref< int >::type >::value ) ?
		"const int& == add_const_ref< int >" : "const int& != add_const_ref< int >" ) << std::endl;
	// 참조이므로 int& : true.
	std::cout << 
		( ( true == boost::is_same< int&, add_const_ref< int& >::type >::value ) ? 
		"int& == add_const_ref< int& >" : "int& != add_const_ref< int& >" ) << std::endl;
	// 참조이므로 int& : false.
	std::cout << 
		( ( true == boost::is_same< const int&, add_const_ref< int& >::type >::value ) ?
		"const int& == add_const_ref< int& >" : "const int& != add_const_ref< int& >" ) << std::endl;
	return 0;
}
