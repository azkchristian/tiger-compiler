/**
 ** \file ast/typable.hxx
 ** \brief Inline methods of ast::Typable.
 */

#pragma once

#include <ast/typable.hh>

namespace ast
{
  // FIXED
  inline void Typable::type_set(const type::Type* t) { (this)->t = t; }
  inline const type::Type* Typable::type_get() const { return this->t; }

} // namespace ast
