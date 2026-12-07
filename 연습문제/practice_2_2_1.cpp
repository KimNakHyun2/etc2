#include <boost/type_traits.hpp>

template <bool is_derived, typename T>
struct convert_type
{
	typedef void type;
};


template <typename T>
struct convert_type <true, T>
{
	typedef T type;
};

template <typename T, typename S>
struct polymorphic_downcast_impl;

template <typename T, typename S>
struct polymorphic_downcast_impl <T&, S>
{
	typedef 
		typename std::remove_reference<T>::type atomic_type;

	typedef 
		typename 
		convert_type < std::is_base_of <S, atomic_type >::value, T>::type& type;
};

template <typename T, typename S>
struct polymorphic_downcast_impl <T*, S>
{
	typedef 
		typename std::remove_pointer<T>::type atomic_type;

	typedef 
		typename 
		convert_type < std::is_base_of <S, atomic_type>::value, T>::type* type;
};

template <typename T, typename S>
inline T polymorphic_downcast(S* s)
{
	return static_cast < typename polymorphic_downcast_impl<T, S>::type > (s);
}

template <typename T, typename S>
inline T polymorphic_downcast(S& s)
{
	return static_cast < typename polymorphic_downcast_impl<T, S>::type > (s);
}

struct A
{
	virtual ~A(){}
};

struct B : A {};

struct C : B {};

struct D {};


int main (int argc, char ** argv)
{

	C c;    
	A* a_ptr = &c;    
	B* b_ptr = polymorphic_downcast< B* >( a_ptr );   
	C* c_ptr = polymorphic_downcast< C* >( a_ptr );   
	C* c_ptr2 = polymorphic_downcast< C* >( b_ptr );     /* Error : D 는 A 를 상속하지 않기 때문에 compile error.    D d;    A* a_ptr_to_d = polymorphic_downcast< A* >( &d );*/     

	A& a_ref = c;    
	B& b_ref = polymorphic_downcast< B& >( a_ref );    
	C& c_ref = polymorphic_downcast< C& >( a_ref );    
	C& c_ref2 = polymorphic_downcast< C& >( b_ref );



	return 0;
}
