template< typename N1, typename N2 >
struct fomula2 : mpl::eval_if<
	mpl::not_equal_to< N1, N2 >,
	typename mpl::eval_if<
	mpl::greater< N1, N2 >,
	typename mpl::minus< N1, N2 >,
	N1
	>,
	typename mpl::plus<
	N1, 
	typename mpl::multiplies< N1, mpl::int_< 2 > >
	>
>::type
{};

int _tmain(int argc, _TCHAR* argv[])
{
	// 2 번 test : N1 = 1, N2 = 1.
	// 1 + ( 1 + 2 ) = 4.
	typedef fomula< mpl::int_< 1 >, mpl::int_< 1 > > type1;
	bool isEqual1 = mpl::equal< type1, mpl::int_< 4 > >::value;

	// 2 번 test : N1 = 1, N2 = 2;
	// 1
	typedef fomula< mpl::int_< 1 >, mpl::int_< 3 > > type2;
	bool isEqual2 = mpl::equal< type2, mpl::int_< 1 > >::value;

	// 2 번 test : N1 = 4, N2 = 1;
	// 4 - 1 = 3
	typedef fomula< mpl::int_< 1 >, mpl::int_< 3 > > type3;
	bool isEqual3 = mpl::equal< type3, mpl::int_< 3 > >::value;

	// 2 번 최적화 test : N1 = 1, N2 = 1.
	// 1 + ( 1 + 2 ) = 4.
	typedef fomula2< mpl::int_< 1 >, mpl::int_< 1 > > type4;
	bool isEqual4 = mpl::equal< type4, mpl::int_< 4 > >::value;

	// 2 번 최적화 test : N1 = 1, N2 = 2;
	// 1
	typedef fomula2< mpl::int_< 1 >, mpl::int_< 3 > > type5;
	bool isEqual5 = mpl::equal< type5, mpl::int_< 1 > >::value;

	// 2 번 최적화 test : N1 = 4, N2 = 1;
	// 4 - 1 = 6
	typedef fomula2< mpl::int_< 1 >, mpl::int_< 3 > > type6;
	bool isEqual6 = mpl::equal< type6, mpl::int_< 3 > >::value;

	return 0;
}
