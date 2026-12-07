// ConsoleApplication.cpp : 콘솔 응용 프로그램에 대한 진입점을 정의합니다.
//

#include "stdafx.h"

#include < iostream >
#include < vector >
#include < algorithm >

#include "boost/static_assert.hpp"
#include < boost/type_traits.hpp >
#include < boost/mpl/vector_c.hpp >
#include < boost/mpl/transform.hpp >
#include < boost/mpl/equal.hpp >
#include < boost/mpl/equal_to.hpp >
#include < boost/mpl/not_equal_to.hpp >
#include < boost/mpl/next.hpp >
#include < boost/mpl/multiplies.hpp >
#include < boost/mpl/placeholders.hpp >
#include < boost/mpl/greater.hpp >
#include < boost/mpl/identity.hpp >
#include < boost/mpl/if.hpp >
#include < boost/typeof/typeof.hpp >

namespace mpl = boost::mpl;
using namespace mpl::placeholders;

//-----------------------------------------------------------------------------
// meta function.
//-----------------------------------------------------------------------------

// const 이면 const_iterator 를,
// const 가 아니면 그냥 iterator 를 반환한다.
template< class Container >
struct make_iterator : mpl::eval_if<
	boost::is_const< Container >,
	mpl::identity< typename Container::const_iterator >,
	mpl::identity< typename Container::iterator >
>
{   
};

template< class Container, class Value >
typename make_iterator< Container >::type container_find( Container& c, Value const& v )
{
	return std::find( c.begin(), c.end(), v );
}

//-----------------------------------------------------------------------------
// Program entry.
//-----------------------------------------------------------------------------

int _tmain(int argc, _TCHAR* argv[])
{
	// vector 생성.
	std::vector< int > myVector;
	for( int i = 0; i < 100; ++i )
		myVector.push_back( i );

	// find.
	std::vector< int >::const_iterator pos = container_find< std::vector< int > const, int >( myVector, 10 );

	// print.
	std::cout << ( *pos ) << std::endl;

	// return.
	return 0;
}

//-----------------------------------------------------------------------------
