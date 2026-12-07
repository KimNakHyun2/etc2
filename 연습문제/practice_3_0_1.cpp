// MetaProgramming.cpp : Defines the entry point for the console application.
//

#include < iostream >
#include < boost/type_traits.hpp >

//---------------------------------------------------------------------------
// binary meta function
//---------------------------------------------------------------------------

template< unsigned long N >
struct binary
{
	BOOST_STATIC_ASSERT( 2 > ( N % 10 ) );
	static unsigned const value = ( binary< N / 10 >::value << 1 ) | N % 10;
}; 

template<>
struct binary< 0 >
{
	static unsigned const value = 0;
};

//---------------------------------------------------------------------------
// Program entry.
//---------------------------------------------------------------------------

void main(int argc, char* argv[])
{
	unsigned const value1 = binary< 1010 >::value; // OK
	unsigned const value2 = binary< 1020 >::value; // ERROR

}
