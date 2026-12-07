#include <vector>
#include <algorithm>
#include <cassert>


#include <boost/assign.hpp>
#include <boost/type_traits/is_const.hpp>
#include <boost/mpl/eval_if.hpp>
#include <boost/mpl/identity.hpp>


namespace mpl = boost::mpl;


template<typename C>
struct iterator_type : mpl::eval_if<
	boost::is_const<C>,
	mpl::identity<typename C::const_iterator>,
	mpl::identity<typename C::iterator>
>
{};


template<typename C, typename V>
typename iterator_type<C>::type find(C & c, const V & v)
{
	return std::find(c.begin(), c.end(), v);
}


int main()
{
	using namespace boost::assign;


	std::vector<int> v1;
	v1 += 1, 2, 30, 40, 500;


	assert(find(v1, 40) != v1.end());
	assert(find(v1, 41) == v1.end());


	const std::vector<int> v2(v1);


	assert(find(v2, 40) != v2.end());
	assert(find(v2, 41) == v2.end());


	return 0;
}

