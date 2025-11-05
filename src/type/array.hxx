/**
 ** \file type/array.hxx
 ** \brief Inline methods for type::Array.
 */
#pragma once

#include <misc/contract.hh>
#include <type/array.hh>

namespace type
{
  // FIXED
  inline const Type& Array::base_type_get() const
  {
    return *(this->base_type_);
  }

} // namespace type
