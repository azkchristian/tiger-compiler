/**
 ** \file ast/escapable.hh
 ** \brief Declaration of ast::Escapable.
 */

#pragma once

#include <ast/fwd.hh>

namespace ast
{
  /// Escapable.
  class Escapable
  {
  protected:
    bool IsEscapeOrNot = true;
    FunctionDec* funDec = nullptr;

  public:
    bool escape_get();
    const bool escape_get() const;
    void escape_set(bool);

    FunctionDec& fundec_get();
    const FunctionDec& fundec_get() const;
    void fundec_set(FunctionDec&);

    // FIXME: Some code was deleted here.
  };
} // namespace ast
#include <ast/escapable.hxx>