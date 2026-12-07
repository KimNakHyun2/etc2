template< class T >
struct type_descriptor_impl
{
	std::ostream& print( std::ostream& out ) const
	{
		if( true == std::is_volatile< T >::value )
		{
			typedef typename std::remove_volatile< T >::type remainType;
			out << type_descriptor_impl< remainType >() << " volatile";
		}
		else if( true == std::is_const< T >::value )
		{
			typedef typename std::remove_const< T >::type remainType;
			out << type_descriptor_impl< remainType >() << " const";
		}
		else if( true == std::is_pointer< T >::value )
		{
			typedef typename std::remove_pointer< T >::type remainType;
			out << type_descriptor_impl< remainType >() << "*";
		}
		else if( true == std::is_reference< T >::value )
		{
			typedef typename std::remove_reference< T >::type remainType;
			out << type_descriptor_impl< remainType >() << "&";
		}
		else if( true == std::is_same< T, long >::value )
		{ 
			out << "long";
		}
		else if( true == std::is_same< T, int >::value )
		{
			out << "int";
		}
		else if( true == std::is_same< T, short >::value )
		{ 
			out << "short";
		}
		else if( true == std::is_same< T, char >::value )
		{
			out << "char";
		}
		else
		{ 
			out << "unknown";
		}
		return out;
	}
};

//---------------------------------------------------------------------------
// 가변 요소 배열을 위한 구현.
//---------------------------------------------------------------------------
template< class T >
struct type_descriptor_impl< T [] >
{
	std::ostream& print( std::ostream& out ) const
	{
		typedef typename std::remove_extent< T >::type remainType;
		out << type_descriptor_impl< remainType >() << "[]";
		return out;
	}
};

//---------------------------------------------------------------------------
// 고정 요소 배열을 위한 구현.
//---------------------------------------------------------------------------
template< class T, size_t N >
struct type_descriptor_impl< T [ N ] >
{
	std::ostream& print( std::ostream& out ) const
	{
		typedef typename std::remove_extent< T >::type remainType;
		out << type_descriptor_impl< remainType >() << "[ " << N << " ]";
		return out;
	}
};

//---------------------------------------------------------------------------
// 함수 형식을 위한 구현.
//---------------------------------------------------------------------------
template< class R, class P >
struct type_descriptor_impl< R ( * )( P ) >
{
	std::ostream& print( std::ostream& out ) const
	{
		out << type_descriptor_impl< R >() << 
			"( * )( " << type_descriptor_impl< P >() << " )";
		return out;
	}
};
template< class R, class P1, class P2 >
struct type_descriptor_impl< R ( * )( P1, P2 ) >
{
	std::ostream& print( std::ostream& out ) const
	{
		out << type_descriptor_impl< R >() << 
			"( * )( " << type_descriptor_impl< P1 >() << ", " <<
			type_descriptor_impl< P2 >() << " )";
		return out;
	}
};

//---------------------------------------------------------------------------
// Output stream << operator overloading for type_descriptor_impl.
//---------------------------------------------------------------------------
template< class T >
std::ostream& operator << ( std::ostream& out, const type_descriptor_impl< T >& desc )
{
	return desc.print( out );
}

//---------------------------------------------------------------------------
// type_descriptor 구현.
//---------------------------------------------------------------------------
template< class T >
struct type_descriptor
{
	std::ostream& print( std::ostream& out ) const
	{
		type_descriptor_impl< T > impl;
		return impl.print( out );
	}
};

//---------------------------------------------------------------------------
// Output stream << operator overloading for type_descriptor.
//---------------------------------------------------------------------------
template< class T >
std::ostream& operator << ( std::ostream& out, const type_descriptor< T >& desc )
{
	return desc.print( out );
}

//---------------------------------------------------------------------------
// Program entry.
//---------------------------------------------------------------------------
int main(int argc, char* argv[])
{

	std::cout << type_descriptor< int ( * )( int argc, char* argv[] ) >() << "\n";
	std::cout << type_descriptor< int ( * )( int argc, char* argv[3] ) >() << "\n";
	std::cout << type_descriptor< int [] >() << std::endl;
	std::cout << type_descriptor< int [3] >() << std::endl;

	std::cout << type_descriptor< int >() << "\n";
	std::cout << type_descriptor< int* >() << "\n";
	std::cout << type_descriptor< int const* >() << "\n";
	std::cout << type_descriptor< int const*& >() << "\n";
	std::cout << type_descriptor< const int* >() << "\n";
	std::cout << type_descriptor< const int*& >() << "\n";
	std::cout << type_descriptor< int* const >() << "\n";
	std::cout << type_descriptor< short int >() << "\n";
	std::cout << type_descriptor< long int >() << "\n";
	std::cout << type_descriptor< char >() << "\n";

	return 0;
}
