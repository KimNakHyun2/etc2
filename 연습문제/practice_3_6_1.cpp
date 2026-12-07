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
// Program entry.
//---------------------------------------------------------------------------

int _tmain(int argc, _TCHAR* argv[])
{
	typedef mpl::apply<
		boost::add_pointer< _ >,
		mpl::apply< boost::add_pointer< _ >, int >::type
	>::type pp;

	BOOST_STATIC_ASSERT( ( boost::is_same< pp, int** >::value ) );

	return 0;
}
