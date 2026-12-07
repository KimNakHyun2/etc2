// MetaProgramming.cpp : Defines the entry point for the console application.
//

#include < iostream >

//---------------------------------------------------------------------------
// Program entry.
//---------------------------------------------------------------------------
//--------------------------------------------------------------------------- 
void main(int argc, char* argv[])
{
	std::cout << typeid( int ).name() << std::endl;
	std::cout << typeid( int const ).name() << std::endl;
	std::cout << typeid( int* ).name() << std::endl;
	std::cout << typeid( int& ).name() << std::endl;
	std::cout << typeid( int const* ).name() << std::endl;
	std::cout << typeid( int const*& ).name() << std::endl;
	std::cout << typeid( const int* ).name() << std::endl;
	std::cout << typeid( const int*& ).name() << std::endl;
	std::cout << typeid( int* const ).name() << std::endl;
	std::cout << typeid( short int ).name() << std::endl;
	std::cout << typeid( long int ).name() << std::endl;
	std::cout << typeid( char ).name() << std::endl;

}
