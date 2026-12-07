class A
 {
 public:
     virtual ~A() {}
 };


 class B : public A
 {
 };


 template<typename Target, typename Source>
 Target polymorphic_downcast(Source *x)
 {
     assert(dynamic_cast<Target>(x) == x);
     return static_cast<Target>(x);
 }


 template<typename Target, typename Source>
 Target polymorphic_downcast(Source & x)
 {
     typedef typename boost::remove_reference<Target>::type noref;
     assert(dynamic_cast<noref *>(&x) == &x);
     return static_cast<Target>(x);
 }


 int main()
 {
     A a;
     B b;


     A *aptr = &b;
     B *bptr = polymorphic_downcast<B *>(aptr);


     // should assert
     /*
     aptr = &a;
     bptr = polymorphic_downcast<B *>(aptr);
     */


     A & aref = b;
     B & bref = polymorphic_downcast<B &>(aref);


     // should assert (not throw an exception)
     /*
     A & aref2 = a;
     B & bref2 = polymorphic_downcast<B &>(aref2);
     */


     return 0;
 }
