// ##############################################################
// Here is another implementation of preorder_view (by xinyu zhu)
// ##############################################################


#include <boost/mpl/or.hpp>
#include "boost/mpl/eval_if.hpp"
#include <boost/mpl/vector.hpp>
#include "boost/mpl/push_back.hpp"


template <class T1, class T2, class T3>
struct tree
{
	typedef tree type;


	typedef T1 root;
	typedef T2 left;
	typedef T3 right;
};


template<class T>
struct is_leaf : mpl::true_
{};


template<class T1, class T2, class T3>
struct is_leaf<tree<T1, T2, T3> > : mpl::false_
{};


template <class seq, class tree_seq>
struct pv
{
	typedef typename tree_seq::root root;
	typedef typename tree_seq::left left;
	typedef typename tree_seq::right right;


	typedef typename mpl::eval_if< is_leaf<root>, mpl::push_back<seq, root>, pv<seq, root> >::type type1;
	typedef typename mpl::eval_if< is_leaf<left>, mpl::push_back<type1, left>, pv<type1, left> >::type type2;
	typedef typename mpl::eval_if< is_leaf<right>, mpl::push_back<type2, right>, pv<type2, right> >::type type;
};


template<class tree_seq>
struct preorder_view
{
	typedef mpl::vector<> seq;
	typedef typename pv<seq, tree_seq>::type type;
};

