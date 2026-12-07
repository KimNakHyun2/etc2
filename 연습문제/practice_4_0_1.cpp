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
// Program entry.
//-----------------------------------------------------------------------------

struct MyStructure
{
};

template< class T >
struct Error
{
	BOOST_STATIC_ASSERT( ( boost::is_same< T, int >::value ) );
	static const bool value = false;
};

int _tmain( int argc, _TCHAR* argv[] )
{
	// OK : is_scalar 가 true 이므로 Error< float > 이 평가되지 않음.
	bool orResult = mpl::or_< boost::is_scalar< int >, Error< float > >::value;
	// OK : is_scalara 가 false 이므로 Error< float > 이 평가되지 않음.
	bool andResult = mpl::and_< boost::is_scalar< MyStructure >, Error< float > >::value;

	return 0;
}

//-----------------------------------------------------------------------------
