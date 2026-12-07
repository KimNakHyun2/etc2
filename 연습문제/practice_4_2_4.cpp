// by Noah Roberts - Engineered Software INC.

/*
** Original used a blank struct for default arguments.  Took the idea of using bools and eval_if
** instead of if_ from Ariel Badichi's answer.
**
** This version adheres to the requirements just a touch better:
**  (1) The MPL version of these operators accept a single argument, Badichi's does not.
**      His version passes all of my tests except the last one.
**
** Also, this version causes warnings similar to the MPL version and has a shallower recursion when
** the final argument is not a bool_ type.
*/

#include <boost/static_assert.hpp>
#include <boost/mpl/bool.hpp>
#include <boost/mpl/eval_if.hpp>
#include <boost/mpl/not.hpp>
#include <boost/mpl/apply.hpp>
#include <boost/mpl/placeholders.hpp>
#include <boost/mpl/int.hpp>

using boost::mpl::_1;


template 
	< 
	typename T1
	, typename T2 = boost::mpl::false_
	, typename T3 = boost::mpl::false_
	, typename T4 = boost::mpl::false_
	, typename T5 = boost::mpl::false_ 
	>
struct logical_or_ :
	boost::mpl::eval_if<T1, T1, logical_or_<T2,T3,T4,T5,boost::mpl::false_> >
{};

// Termination clause
template <typename T1>
struct logical_or_<T1,boost::mpl::false_,boost::mpl::false_,boost::mpl::false_,boost::mpl::false_> :
	boost::mpl::bool_<T1::type::value>
{};

template 
	< 
	typename T1
	, typename T2 = boost::mpl::true_
	, typename T3 = boost::mpl::true_
	, typename T4 = boost::mpl::true_
	, typename T5 = boost::mpl::true_ 
	>
struct logical_and_ :
	boost::mpl::eval_if<T1, logical_and_<T2,T3,T4,T5,boost::mpl::true_>, T1>
{};

// Termination clause
template <typename T1>
struct logical_and_<T1,boost::mpl::true_,boost::mpl::true_,boost::mpl::true_,boost::mpl::true_> :
	boost::mpl::bool_<T1::type::value>
{};

// Metafuction that takes metafunction as argument - for testing lambda expressions.
template < typename F, typename X >
struct twice
	: boost::mpl::apply<F, typename boost::mpl::apply<F,X>::type>::type
{};

// Error tester - invalid metafunction.
struct error {};

int main(void)
{
	using boost::mpl::true_;
	using boost::mpl::false_;
	using boost::mpl::_1;

	// Same tests as previous exercize
	BOOST_STATIC_ASSERT((logical_or_ < true_, true_ >::value));
	BOOST_STATIC_ASSERT((logical_or_ < true_, false_ >::value));
	BOOST_STATIC_ASSERT((logical_or_ < false_, true_ >::value));
	BOOST_STATIC_ASSERT((!logical_or_ < false_, false_ >::value));
	BOOST_STATIC_ASSERT((logical_or_<true_, error>::value));

	// Test 5 args
	BOOST_STATIC_ASSERT((logical_or_ < false_, false_, false_, false_, true_ >::value));
	BOOST_STATIC_ASSERT((logical_or_ < false_, false_, false_, true_, error >::value));

	// Same as previous exercize
	BOOST_STATIC_ASSERT((logical_and_<true_, true_ >::value));
	BOOST_STATIC_ASSERT((!logical_and_<true_, false_>::value));
	BOOST_STATIC_ASSERT((!logical_and_<false_, true_>::value));
	BOOST_STATIC_ASSERT((!logical_and_<false_, false_>::value));
	BOOST_STATIC_ASSERT((!logical_and_<false_, error>::value));

	// Test 5 args
	BOOST_STATIC_ASSERT((!logical_and_<true_,true_,true_,true_,false_>::value));
	BOOST_STATIC_ASSERT((!logical_and_<true_,true_,true_,false_,error>::value));

	// Test lambda expressions
	BOOST_STATIC_ASSERT((twice< logical_and_<true_, _1>, true_>::value));

	// Test non-bool types - generates warnings on some platforms, but does compile and work with mpl versions.
	using boost::mpl::int_;
	BOOST_STATIC_ASSERT((logical_and_< int_<5>, int_<7> >::value));
	BOOST_STATIC_ASSERT((!logical_and_< int_<5>, int_<0> >::value));

	// MPL versions accept a single argument
	BOOST_STATIC_ASSERT((logical_or_< true_ >::value));

	return 0;
}
