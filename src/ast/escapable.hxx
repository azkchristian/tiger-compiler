/**
 ** \file ast/escapable.hxx
 ** \brief Inline methods of ast::Escapable.
 */

#pragma once

#include <ast/escapable.hh>

namespace ast
{
  // FIXME: Some code was deleted here.
  inline bool Escapable::escape_get() { return IsEscapeOrNot; }

  inline const bool Escapable::escape_get() const { return IsEscapeOrNot; }

  inline void Escapable::escape_set(bool nouv) { IsEscapeOrNot = nouv; }

  inline const FunctionDec& Escapable::fundec_get() const { return *funDec; }

  inline FunctionDec& Escapable::fundec_get() { return *funDec; }

  inline void Escapable::fundec_set(FunctionDec& tg) { funDec = &tg; }
} // namespace ast
