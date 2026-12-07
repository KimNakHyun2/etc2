// MetaProgramming.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"

#include < iostream >
#include < boost/type_traits.hpp >
#include < boost/mpl/transform.hpp >
#include < boost/mpl/placeholders.hpp >
#include < boost/mpl/lambda.hpp >
#include < boost/mpl/equal.hpp >
#include < boost/mpl/vector_c.hpp >
#include < boost/mpl/multiplies.hpp >

namespace mpl = boost::mpl;
using namespace mpl::placeholders;

//---------------------------------------------------------------------------
// Program entry.
//---------------------------------------------------------------------------

int _tmain(int argc, _TCHAR* argv[])
{
	typedef mpl::transform<
		mpl::vector_c< int, 1, 2, 3 >::type,
		mpl::multiplies< _1, _1 > >::type newType;

	bool isSame = mpl::equal< mpl::vector_c< int, 1, 4, 9 >::type, newType >::value; // true

	return 0;
}
