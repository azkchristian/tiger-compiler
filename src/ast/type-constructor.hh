/**
 ** \file ast/type-constructor.hh
 ** \brief Declaration of ast::TypeConstructor.
 */

#pragma once

#include <ast/fwd.hh>
#include <type/fwd.hh>

namespace ast
{
  /** \class ast::TypeConstructor
     ** \brief Create a new type.
     */

  class TypeConstructor
  {
  public:
    // FIXED
    TypeConstructor() = default;
    TypeConstructor(const type::Type* t);
    ~TypeConstructor();

    void create_type_set(const type::Type* t);
    const type::Type* created_type_get() const;

  private:
    const type::Type* t_;
  };
} // namespace ast
#include <ast/type-constructor.hxx>
