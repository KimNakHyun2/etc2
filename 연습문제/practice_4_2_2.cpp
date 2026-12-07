#include <boost/static_assert.hpp>
#include <boost/mpl/bool.hpp>
#include <boost/mpl/eval_if.hpp>


namespace mpl = boost::mpl;


class error {}; // no ::type


template<typename T1, typename T2, typename T3 = mpl::false_, typename T4 = mpl::false_, typename T5 = mpl::false_>
struct logical_or : mpl::eval_if<T1, mpl::true_, logical_or<T2, T3, T4, T5, mpl::false_> > {};


template<>
struct logical_or<mpl::false_, mpl::false_, mpl::false_, mpl::false_, mpl::false_> : mpl::false_ {};


template<typename T1, typename T2, typename T3 = mpl::true_, typename T4 = mpl::true_, typename T5 = mpl::true_>
struct logical_and : mpl::eval_if<T1, logical_and<T2, T3, T4, T5, mpl::true_>, mpl::false_> {};


template<>
struct logical_and<mpl::true_, mpl::true_, mpl::true_, mpl::true_, mpl::true_> : mpl::true_ {};


int main()
{
	BOOST_STATIC_ASSERT((logical_or<mpl::true_, error>::type::value));
	BOOST_STATIC_ASSERT((!logical_or<mpl::false_, mpl::false_>::type::value));
	BOOST_STATIC_ASSERT((logical_or<mpl::false_, mpl::false_, mpl::true_>::type::value));
	BOOST_STATIC_ASSERT((!logical_or<mpl::false_, mpl::false_, mpl::false_>::type::value));
	BOOST_STATIC_ASSERT((logical_or<mpl::false_, mpl::false_, mpl::false_, mpl::true_>::type::value));
	BOOST_STATIC_ASSERT((!logical_or<mpl::false_, mpl::false_, mpl::false_, mpl::false_>::type::value));
	BOOST_STATIC_ASSERT((logical_or<mpl::false_, mpl::false_, mpl::false_, mpl::false_, mpl::true_>::type::value));
	BOOST_STATIC_ASSERT((!logical_or<mpl::false_, mpl::false_, mpl::false_, mpl::false_, mpl::false_>::type::value));


	BOOST_STATIC_ASSERT((!logical_and<mpl::false_, error>::type::value));
	BOOST_STATIC_ASSERT((logical_and<mpl::true_, mpl::true_>::type::value));
	BOOST_STATIC_ASSERT((!logical_and<mpl::true_, mpl::true_, mpl::false_>::type::value));
	BOOST_STATIC_ASSERT((logical_and<mpl::true_, mpl::true_, mpl::true_>::type::value));
	BOOST_STATIC_ASSERT((!logical_and<mpl::true_, mpl::true_, mpl::true_, mpl::false_>::type::value));
	BOOST_STATIC_ASSERT((logical_and<mpl::true_, mpl::true_, mpl::true_, mpl::true_>::type::value));
	BOOST_STATIC_ASSERT((!logical_and<mpl::true_, mpl::true_, mpl::true_, mpl::true_, mpl::false_>::type::value));
	BOOST_STATIC_ASSERT((logical_and<mpl::true_, mpl::true_, mpl::true_, mpl::true_, mpl::true_>::type::value));


	return 0;
}

