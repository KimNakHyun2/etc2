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

// 첫 번째 인자 test 하고 결과 반환하는 wrapper.
template< bool T, class Second >
struct logical_or_impl;

// 첫 번째 매개변수가 true 일 때에 대한 부분 특수화.
template< class Second >
struct logical_or_impl< true, Second >
{
	static bool const value = true;
};

// 첫 번째 인자가 false 일 때에 대한 부분 특수화.
template< class Second >
struct logical_or_impl< false, Second >
{
	static bool const value = Second::value;
};

// logical_or meta function.
template< class First, class Second >
struct logical_or
{
	typedef logical_or< First, Second > type;
	static bool const value = logical_or_impl< First::value, Second >::value;
};

//-----------------------------------------------------------------------------
// logical_and meta function.
//-----------------------------------------------------------------------------

// 첫 번째 인자 test 하고 결과 반환하는 wrapper.
template< bool T, class Second >
struct logical_and_impl;

// 첫 번째 매개변수가 true 일 때에 대한 부분 특수화.
template< class Second >
struct logical_and_impl< true, Second >
{
	static bool const value = Second::value;
};

// 첫 번째 인자가 false 일 때에 대한 부분 특수화.
template< class Second >
struct logical_and_impl< false, Second >
{
	static bool const value = false;
};

// logical_and meta function.
template< class First, class Second >
struct logical_and
{
	typedef logical_and< First, Second > type;
	static bool const value = logical_and_impl< First::value, Second >::value;
};

//-----------------------------------------------------------------------------
// Program entry.
//-----------------------------------------------------------------------------

int _tmain(int argc, _TCHAR* argv[])
{
	// OK : is_scalar 가 true 이므로 Error< float > 이 평가되지 않음.
	bool orResult = logical_or< boost::is_scalar< int >, Error< float > >::value;
	// OK : is_scalara 가 false 이므로 Error< float > 이 평가되지 않음.
	bool andResult = logical_and< boost::is_scalar< MyStructure >, Error< float > >::value;

	return 0;
}

//-----------------------------------------------------------------------------
