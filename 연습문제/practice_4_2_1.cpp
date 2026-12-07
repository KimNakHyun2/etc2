// ConsoleApplication.cpp : 콘솔 응용 프로그램에 대한 진입점을 정의합니다.
//

#include "stdafx.h"
#include < iostream >

#include "boost/static_assert.hpp"
#include < boost/type_traits.hpp >
#include < boost/mpl/vector_c.hpp >
#include < boost/mpl/transform.hpp >
#include < boost/mpl/equal.hpp >
#include < boost/mpl/placeholders.hpp >
#include < boost/mpl/if.hpp >
#include < vector >

namespace mpl = boost::mpl;
using namespace mpl::placeholders;

//-----------------------------------------------------------------------------
// Structure.
//-----------------------------------------------------------------------------

struct MyStructure
{
};

// 기본값을 설정하기 위한 구조체 정의.
struct none_{};

//-----------------------------------------------------------------------------
// Error meta function.
//-----------------------------------------------------------------------------

template< class T >
struct Error
{
	BOOST_STATIC_ASSERT( ( boost::is_same< T, int >::value ) );

	typedef Error< T > type;
	static bool const value = false;
};

//-----------------------------------------------------------------------------
// logical_or meta function.
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
// logical_and meta function.
//-----------------------------------------------------------------------------

// logical_and 선언.
template< class C1, class C2, class C3 = none_, class C4 = none_, class C5 = none_ >
struct logical_and;

// 2 개 매개변수를 위한 부분 특수화.
template< class C1, class C2 >
struct logical_and< C1, C2, none_, none_, none_ >
{
	typedef logical_and< C1, C2, none_, none_, none_ > type;
	typedef typename mpl::eval_if<
		C1, // 첫 번째가 true 이면,
		C2, // 두 번째를 평가.
		C1 // 자신을 반환.
	>::type evaluation;
	static bool const value = evaluation::value;
};

// 3 개 매개변수를 위한 부분 특수화.
template< class C1, class C2, class C3 >
struct logical_and< C1, C2, C3, none_, none_ >
{
	typedef logical_and< C1, C2, C3, none_, none_ > type;
	typedef typename mpl::eval_if<
		C1, // 첫 번째가 true 이면,
		logical_and< C2, C3 >, // 그 다음을 평가.
		C1 // 자신을 반환.
	>::type evaluation;
	static bool const value = evaluation::value;
};

// 4 개 매개변수를 위한 부분 특수화.
template< class C1, class C2, class C3, class C4 >
struct logical_and< C1, C2, C3, C4, none_ >
{
	typedef logical_and< C1, C2, C3, C4, none_ > type;
	typedef typename mpl::eval_if<
		C1, // 첫 번째가 true 이면,
		logical_and< C2, C3, C4 >, // 그 다음을 평가.
		C1 // 자신을 반환.
	>::type evaluation;
	static bool const value = evaluation::value;
};

// 5 개 매개변수를 위한 메타 함수.
template< class C1, class C2, class C3, class C4, class C5 >
struct logical_and
{
	typedef logical_and< C1, C2, C3, C4, C5 > type;
	typedef typename mpl::eval_if<
		C1, // 첫 번째가 true 이면,
		logical_and< C2, C3, C4, C5 >, // 그 다음을 평가.
		C1 // 자신을 반환.
	>::type evaluation;
	static bool const value = evaluation::value;
};

//-----------------------------------------------------------------------------
// Program entry.
//-----------------------------------------------------------------------------

int _tmain(int argc, _TCHAR* argv[])
{
	// OK.
	bool andResult = logical_and<
		mpl::true_,
		mpl::true_,
		mpl::true_,
		mpl::false_, // 여기에서 false 이므로.
		Error< float > // 평가되지 않음.
	>::value;

	// ERROR.
	bool andResult = logical_and<
		mpl::true_,
		mpl::true_,
		mpl::true_,
		mpl::true_, // 여기에서 true 이므로 넘어 가서
		Error< float > // 평가되어 버림. error C2338: ( boost::is_same< T, int >::value )

		return 0;
}

//-----------------------------------------------------------------------------
