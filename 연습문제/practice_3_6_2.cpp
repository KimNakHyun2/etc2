#include <boost/static_assert.hpp>
#include <boost/mpl/placeholders.hpp>
#include <boost/mpl/apply.hpp>
#include <boost/mpl/int.hpp>
#include <boost/mpl/plus.hpp>
#include <boost/mpl/lambda.hpp>


namespace mpl = boost::mpl;
using namespace mpl::placeholders;


struct twice_lambda
{
	template<typename F, typename X>
	struct apply : mpl::apply<F, typename mpl::apply<F, X>::type> {};
};


int main()
{
	typedef mpl::int_<5>::type five;
	typedef mpl::plus<_1, _1> unary_plus;


	BOOST_STATIC_ASSERT((mpl::apply<twice_lambda, unary_plus, five>::type::value == 20));


	return 0;
}

