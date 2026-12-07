// MetaProgramming.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"

#include < iostream >
#include < boost/type_traits.hpp >
#include < boost/mpl/placeholders.hpp >
#include < boost/mpl/lambda.hpp >
#include < boost/mpl/apply.hpp >

namespace mpl = boost::mpl;
using namespace mpl::placeholders;

//---------------------------------------------------------------------------
// twice meta function.
//---------------------------------------------------------------------------

template< class F, class T >
struct twice : mpl::apply< F, typename mpl::apply< F, T >::type >{};

//---------------------------------------------------------------------------
// Program entry.
//---------------------------------------------------------------------------

int _tmain(int argc, _TCHAR* argv[])
{
	typedef twice< boost::add_pointer< _1 >, int >::type pp;
	typedef twice< boost::add_pointer< _1 >, pp >::type pppp;

	BOOST_STATIC_ASSERT( ( boost::is_same< int****, pppp >::value ) );

	return 0;
}
