// by Pablo Aguilar
#include <boost/mpl/print.hpp>
#include <boost/mpl/if.hpp>


template<int N, int D>
struct divides
{
	// Loop until we reach 1, or the largest number D that divides N
	enum
	{
		value = ((N % D) == 0)
		? true
		: divides<N, D - 1>::value
	};
};


template<int N>
struct divides<N,1>
{
	enum { value = false };
};


template<int N>
struct is_prime
{
	enum { value = !divides<N,N - 1>::value };
};


template<int N>
struct show_primes
	: show_primes<N - 1>
{
	typename boost::mpl::if_c<
		is_prime<N>::value
		, boost::mpl::print<is_prime<N> >
		, int
	>::type m_print;
};


// Terminate loop
template<>
struct show_primes<1>
{
	enum { value = false };
};


int main()
{
	int x = show_primes<100>::value;
	std::cin.get();
	return 0;
}

