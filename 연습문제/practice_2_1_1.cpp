#include <boost/type_traits.hpp>

//---------------------------------------------------------------------------
// replace_type 구현.
//---------------------------------------------------------------------------
//----- replace_type_impl meta function : 실제로 최종 type 결정함.
template< bool Match, class Old, class New >
struct replace_type_impl
{
	typedef Old type;
};

//----- matching 되는 것이 있을 때, replace_type 의 내부 구현 특수화.
template< class Old, class New >
struct replace_type_impl< true, Old, New >
{
	typedef New type;
};

//----- replace_type meta function.
template< class C, class X, class Y >
struct replace_type
{
	typedef typename replace_type_impl< boost::is_same< C, X >::value, C, Y >::type type;
};

//----- pointer 에 대한 replace_type 의 부분 특수화.
template< class C, class X, class Y >
struct replace_type< C*, X, Y >
{
	typedef typename replace_type_impl< boost::is_same< C, X >::value, C, Y >::type* type;
};

//----- pointer 배열에 대한 replace_type 부분 특수화.
template< class C, class X, class Y, size_t N >
struct replace_type< C const * [ N ], X const, Y >
{
	typedef typename replace_type_impl< boost::is_same< C, X >::value, C const, Y >::type* type [ N ];
};

//----- 함수에 대한 replace_type 부분 특수화.
template< class Return, class Param, class X, class Y >
struct replace_type< Return& ( * )( Param& ), X&, Y& >
{
	typedef typename replace_type_impl< boost::is_same< Return, X >::value, Return, Y >::type& return_type;
	typedef typename replace_type_impl< boost::is_same< Param, X >::value, Param, Y >::type& param_type;
	typedef return_type ( *type ) ( param_type );
};

//---------------------------------------------------------------------------
// Program entry.
//---------------------------------------------------------------------------
int _tmain(int argc, char* argv[])
{
	bool isIntPtr = boost::is_same< replace_type< void*, void, int >::type, int* >::value;
	bool isLongPtrArray = boost::is_same< replace_type< int const * [10], int const, long >::type, long* [10] >::value;
	bool isLongFunc = boost::is_same< replace_type< char& ( * )( char& ), char&, long& >::type, long& ( * )( long& ) >::value;
	return 0;
}
