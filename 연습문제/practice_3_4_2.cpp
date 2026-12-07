#include <boost/static_assert.hpp>
#include <boost/type_traits/is_same.hpp>
#include <boost/type_traits/add_pointer.hpp>
#include <boost/mpl/apply.hpp>
#include <boost/mpl/placeholders.hpp>
#include <boost/mpl/lambda.hpp>


namespace mpl = boost::mpl;
using namespace mpl::placeholders;


template<typename F, typename T>
struct twice : mpl::apply<F, typename mpl::apply<F, T>::type> {};


int main()
{
	typedef mpl::lambda<boost::add_pointer<_> >::type add_pointer_lambda;
	typedef twice<twice<add_pointer_lambda, _>, int>::type p;


	BOOST_STATIC_ASSERT((boost::is_same<int ****, p>::value));


	return 0;
}

