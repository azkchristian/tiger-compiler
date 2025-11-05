/**
 ** \file bind/renamer.cc
 ** \brief Implementation of bind::Renamer.
 */

#include <bind/renamer.hh>

namespace bind
{
  using namespace ast;

  // FIXED
  Renamer::Renamer()
    : table_(std::map<const ast::Dec*, misc::symbol>())
  {}

  void Renamer::operator()(ast::VarDec& e)
  {
    visit(e, &e);
    super_type::operator()(e);
  }

  void Renamer::operator()(ast::FunctionDec& e)
  {
    visit(e, &e);
    super_type::operator()(e);
  }

  void Renamer::operator()(ast::TypeDec& e)
  {
    visit(e, &e);
    super_type::operator()(e);
  }

  void Renamer::operator()(ast::CallExp& e)
  {
    visit(e, e.def_get());
    super_type::operator()(e);
  }

  void Renamer::operator()(ast::SimpleVar& e)
  {
    visit(e, e.def_get());
    super_type::operator()(e);
  }

  void Renamer::operator()(ast::NameTy& e)
  {
    visit(e, e.def_get());
    super_type::operator()(e);
  }

} // namespace bind
