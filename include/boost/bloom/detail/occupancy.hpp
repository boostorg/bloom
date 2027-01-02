/* Copyright 2027 Joaquin M Lopez Munoz.
 * Distributed under the Boost Software License, Version 1.0.
 * (See accompanying file LICENSE_1_0.txt or copy at
 * http://www.boost.org/LICENSE_1_0.txt)
 *
 * See https://www.boost.org/libs/bloom for library home page.
 */

#ifndef BOOST_BLOOM_DETAIL_OCCUPANCY_HPP
#define BOOST_BLOOM_DETAIL_OCCUPANCY_HPP

#include <boost/config.hpp>
#include <boost/core/bit.hpp>
#include <cstdint>
#include <cstddef>
#include <cstring>

namespace boost{
namespace bloom{
namespace detail{

BOOST_FORCEINLINE std::size_t occupancy(
  const unsigned char* p,std::size_t n)noexcept
{
  std::size_t res=0;
  for(;n>=sizeof(std::uint64_t);n-=sizeof(std::uint64_t)){
    std::uint64_t x;
    std::memcpy(&x,p,sizeof(x));
    res+=(std::size_t)core::popcount(x);
    p+=sizeof(x);
  }
  for(;n;--n)res+=(std::size_t)core::popcount(*p++);
  return res;
}

} /* namespace detail */
} /* namespace bloom */
} /* namespace boost */

#endif
