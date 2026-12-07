/**
 Exercise 4-2.
 Allow logical_or and logical_and to get up to 5 arguments
 */


 #include <boost/static_assert.hpp>
 #include <boost/type_traits/add_pointer.hpp>
 #include <boost/mpl/or.hpp>
 #include <boost/mpl/and.hpp>
 #include <boost/mpl/bool.hpp>


 #include <iostream>


 namespace mpl=boost::mpl;


 /** the structute does not have
 required members and can not be used
 with or_/and_
 */
 struct invalid_2
 {
 };


 /** General specialization for logic_or_imp is true_. This is the most
 common case because it comes true if at least one of parameters is true.
 */
 template<bool b, typename T2, typename T3, typename T4, typename T5> 
 struct logic_or_imp_5 : 
	mpl::true_
 {
 };


 /** Specialization when all parameters are false. It obviously gives us false_
 */
 template<> 
 struct logic_or_imp_5<false, false_, false_, false_, false_> : 
	mpl::false_
 {
 };


 /** Specialization when the first boolean argument is false. In this case
 we need to check first of others 4 arguments. To do so we will swicth the first and the last arguments
 and replace last argument with false_. Obviously it does not change value
 of logical expression. This template will be called recursively till first "true" 
 parameter will be found or all parameters will be checked. 
 The case when all parameters are found be "false" is the case above and it gives us false_
 */
 template<typename T2, typename T3, typename T4, typename T5> 
 struct logic_or_imp_5<false, typename T2, typename T3, typename T4, typename T5> : 
	logic_or_imp_5<T2::value, typename T3, typename T4, typename T5, false_>
 {
 };


 /** Implemantation of the logic_or that evaluates next parameters only if it is needed. 
 Note that it uses default values for all parameters after the second.
 */
 template<typename T1, typename T2, typename T3 = false_, typename T4 = false_, typename T5 = false_>  
 struct logic_or_5 : logic_or_imp_5< T1::value, T2, T3, T4, T5 >
 {
 };


 /** General specialization for logic_and_imp is false_. This is the most
 common case because it comes true if at least one of the parameters is false.
 */
 template<bool b, typename T2, typename T3, typename T4, typename T5> 
 struct logic_and_imp_5 : 
	mpl::false_
 {
 };


 /** Specialization when all parameters are true. It obviously gives us true_
 */
 template<> 
 struct logic_and_imp_5<true, true_, true_, true_, true_> : 
	mpl::true_
 {
 };


 /** Specialization when the first boolean argument is true. In this case
 we need to check first of others 4 arguments. To do so we will swicth the first and the last arguments
 and replace last argument with true_. Obviously it does not change value
 of logical expression. This template will be called recursively till first "false" 
 parameter will be found or all parameters will be checked. 
 The case when all parameters are found be "true" is the case above and it gives us true_
 */
 template<typename T2, typename T3, typename T4, typename T5> 
 struct logic_and_imp_5<true, typename T2, typename T3, typename T4, typename T5> : 
	logic_or_imp_5<T2::value, typename T3, typename T4, typename T5, true_>
 {
 };


 /** Implemantation of the logic_and that evaluates next parameters only if it is needed. 
 Note that it uses default values for all parameters after the second.
 */
 template<typename T1, typename T2, typename T3 = true_, typename T4 = true_, typename T5 = true_>  
 struct logic_and_5 : logic_and_imp_5< T1::value, T2, T3, T4, T5 >
 {
 };


 int main()
 {
	std::cout<<std::endl<<"Exercise 4.2"<<std::endl;	


	// compiler makes its decsion from the first
	// parameters and does not evaluate the rest
	logic_or_5<mpl::false_, mpl::false_, mpl::true_, invalid_2, invalid_2>::type::value;
	logic_or_5<mpl::false_, mpl::false_, mpl::true_, invalid_2>::type::value;



	// compiler makes its decsion from the first
	// parameters and does not evaluate the rest
	logic_and_5<mpl::false_, invalid_2>::type::value;
	logic_and_5<mpl::true_, mpl::true_, mpl::false_, invalid_2, invalid_2>::type::value;


        return 0;	
 }

