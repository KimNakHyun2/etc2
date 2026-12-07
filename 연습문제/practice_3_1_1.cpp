// MetaProgramming.cpp : Defines the entry point for the console application.
//

#include < iostream >
#include < boost/type_traits.hpp >
#include < boost/mpl/transform.hpp >
#include < boost/mpl/placeholders.hpp >
#include < boost/mpl/lambda.hpp >
#include < boost/mpl/equal.hpp >
#include < boost/mpl/vector_c.hpp >

namespace mpl = boost::mpl;
using namespace mpl::placeholders;

//---------------------------------------------------------------------------
// Program entry.
//---------------------------------------------------------------------------

void main(int argc, char* argv[])
{
	typedef mpl::transform<
		mpl::vector_c< int, 1, 2, 3 >::type,
		mpl::vector_c< int, 1, 1, 1 >::type,
		mpl::plus< _1, _2 > >::type newType;

	//typedef mpl::vector_c<int, 1, 2, 3> v1;
	//typedef mpl::transform<v1, mpl::plus<_, mpl::int_<1> > >::type v2;
	//typedef mpl::vector_c<int, 2, 3, 4> expected;

	bool isSame = mpl::equal< mpl::vector_c< int, 2, 3, 4 >::type, newType >::value; // true
	bool isSame2 = mpl::equal< mpl::vector_c< int, 4, 5, 6 >::type, newType >::value; // false

}
