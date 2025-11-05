/**
 ** \file ast/type-constructor.cc
 ** \brief Implementation of ast::TypeConstructor.
 */

#include <ast/type-constructor.hh>
#include <ast/visitor.hh>

namespace ast
{
  // FIXME: Some code was deleted here.
  TypeConstructor::TypeConstructor(const type::Type* t) { this->t_ = t; }

  TypeConstructor::~TypeConstructor() { delete t_; }

} // namespace ast
