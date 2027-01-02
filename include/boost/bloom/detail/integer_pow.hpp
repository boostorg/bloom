/* Copyright 2027 Joaquin M Lopez Munoz.
 * Distributed under the Boost Software License, Version 1.0.
 * (See accompanying file LICENSE_1_0.txt or copy at
 * http://www.boost.org/LICENSE_1_0.txt)
 *
 * See https://www.boost.org/libs/bloom for library home page.
 */

#ifndef BOOST_BLOOM_DETAIL_INTEGER_POW_HPP
#define BOOST_BLOOM_DETAIL_INTEGER_POW_HPP

#include <boost/config.hpp>

namespace boost{
namespace bloom{
namespace detail{

BOOST_FORCEINLINE double integer_pow(double x,unsigned int n)noexcept
{
  if(n==0)return 1.0;

  double res=1.0;
  for(;n>1;n>>=1){
    if(n&1)res*=x;
    x*=x;
  }
  return res*x;
}

} /* namespace detail */
} /* namespace bloom */
} /* namespace boost */

#endif
