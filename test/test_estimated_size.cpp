/* Copyright 2027 Joaquin M Lopez Munoz.
 * Distributed under the Boost Software License, Version 1.0.
 * (See accompanying file LICENSE_1_0.txt or copy at
 * http://www.boost.org/LICENSE_1_0.txt)
 *
 * See https://www.boost.org/libs/bloom for library home page.
 */

#include <boost/core/bit.hpp>
#include <boost/core/lightweight_test.hpp>
#include <boost/core/detail/splitmix64.hpp>
#include <boost/mp11/algorithm.hpp>
#include <cmath>
#include <cstdint>
#include <cstring>
#include "test_types.hpp"
#include "test_utilities.hpp"

using namespace test_utilities;


template<typename Filter>
void test_estimated_size()
{
  using filter=rehash_filter<
    revalue_filter<Filter,std::uint64_t>,
    boost::hash<std::uint64_t>
  >;

  for(std::size_t m:{0u, 100u, 10000u, 10000000u}){
    filter                    f(m);
    const filter&             cf=f;
    std::size_t               n=0,
                              delta=m/10;
    boost::detail::splitmix64 rng(42);
    for(;;){
      auto en=cf.estimated_size();
      if(n==0){
        BOOST_TEST_EQ(en,0u);
      }
      else{
        std::size_t z=f.capacity();
        for(auto x:f.array())z-=boost::core::popcount(x);
        if(z==0){
          BOOST_TEST_EQ(en,SIZE_MAX);
        }
        else{
          BOOST_TEST_GT(en,0u);
          double rerr=std::fabs(((double)n-en)/n);
          BOOST_TEST_LE(rerr,5.0/std::sqrt((double)z));
        }
      }
      if(n>=m)break;
      for(auto i=delta;i--;){
        f.insert(rng());
        ++n;
      }
    }
    if(m!=0){
      auto a=f.array();
      std::memset(a.data(),0xff,a.size());
      auto en=cf.estimated_size();
      BOOST_TEST_EQ(en,SIZE_MAX);

      a[a.size()-1]&=0xfe;
      en=cf.estimated_size();
      BOOST_TEST_LT(en,SIZE_MAX);
      BOOST_TEST_GT(en,0u);
    }
  }
}

struct lambda
{
  template<typename T>
  void operator()(T)
  {
    using filter=typename T::type;

    test_estimated_size<filter>();
  }
};

int main()
{
  boost::mp11::mp_for_each<identity_test_types>(lambda{});
  return boost::report_errors();
}
