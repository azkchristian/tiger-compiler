/**
 ** \file ast/type-constructor.hxx
 ** \brief Inline methods of ast::TypeConstructor.
 */

#pragma once

#include <ast/type-constructor.hh>
#include <type/types.hh>

namespace ast
{
  // FIXED
  inline void TypeConstructor::create_type_set(const type::Type* t)
  {
    this->t_ = t;
  }

  inline const type::Type* TypeConstructor::created_type_get() const
  {
    return this->t_;
  }
} // namespace ast
