/* Copyright 2025-2027 Joaquin M Lopez Munoz.
 * Distributed under the Boost Software License, Version 1.0.
 * (See accompanying file LICENSE_1_0.txt or copy at
 * http://www.boost.org/LICENSE_1_0.txt)
 *
 * See https://www.boost.org/libs/bloom for library home page.
 */

#ifndef BOOST_BLOOM_DETAIL_BLOCK_FORMULAS_HPP
#define BOOST_BLOOM_DETAIL_BLOCK_FORMULAS_HPP

#include <boost/bloom/detail/integer_pow.hpp>
#include <boost/bloom/detail/occupancy.hpp>
#include <boost/config.hpp>
#include <cmath>
#include <cstddef>

namespace boost{
namespace bloom{
namespace detail{

template<std::size_t K>
struct block_formulas
{
  static BOOST_FORCEINLINE double fpr(std::size_t i,std::size_t w_eff)noexcept
  {
    return detail::integer_pow(1.0-std::pow(1.0-1.0/w_eff,(double)K*i),K);
  }

  static BOOST_FORCEINLINE double mp(
    const unsigned char* p,std::size_t w)noexcept
  {
    return detail::integer_pow((double)detail::occupancy(p,w/CHAR_BIT)/w,K);
  }

  static BOOST_FORCEINLINE double hp(std::size_t w)noexcept
  {
    return 1.0-std::pow(1.0-1.0/w,(double)K);
  }
};

} /* namespace detail */
} /* namespace bloom */
} /* namespace boost */
#endif
