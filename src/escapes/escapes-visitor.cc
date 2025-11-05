/**
 ** \file escapes/escapes-visitor.cc
 ** \brief Implementation for escapes/escapes-visitor.hh.
 */

#include <ast/all.hh>
#include <ast/escapable.hh>
#include <escapes/escapes-visitor.hh>
#include <misc/contract.hh>

namespace escapes
{
  // FIXME: Some code was deleted here.
  void EscapesVisitor::operator()(ast::FunctionDec& func)
  {
    auto stock = fundec_point;
    fundec_point = &func;
    super_type::operator()(func);
    fundec_point = stock;
  }

  void EscapesVisitor::operator()(ast::SimpleVar& simple)
  {
    if (fundec_point != &simple.def_get()->fundec_get())
      {
        simple.def_get()->escape_set(true);
      }
    super_type::operator()(simple);
  }

  void EscapesVisitor::operator()(ast::VarDec& vardec)
  {
    vardec.escape_set(false);
    vardec.fundec_set(*fundec_point);
    super_type::operator()(vardec);
  }

} // namespace escapes
