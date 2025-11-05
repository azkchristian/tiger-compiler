/**
 ** \file bind/binder.cc
 ** \brief Implementation for bind/binder.hh.
 */

#include <ast/all.hh>
#include <bind/binder.hh>

#include <misc/contract.hh>
#include "binder.hh"

namespace bind
{
  /*-----------------.
      | Error handling.  |
      `-----------------*/

  /// The error handler.
  const misc::error& Binder::error_get() const { return error_; }

  // FIXED
  Binder::Binder()
  {
    binder_map_fun.scope_begin();
    binder_map_var.scope_begin();
    binder_map_ty.scope_begin();
    binder_map_loops.scope_begin();
  }

  void Binder::operator()(ast::SimpleVar& e)
  {
    if (binder_map_var.get(e.name_get()))
      e.def_set(binder_map_var.get(e.name_get()));
    else
      error_ << misc::error::error_type::bind << e.location_get()
             << ": undeclared variable: " << e.name_get() << "\n";
  }

  void Binder::operator()(ast::CallExp& e)
  {
    if (!binder_map_fun.get(e.name_get()))
      {
        error_ << misc::error::error_type::bind << e.location_get()
               << ": undeclared function: " << e.name_get() << "\n";
        return;
      }

    e.def_set(binder_map_fun.get(e.name_get()));
    for (auto arg : e.args_get())
      {
        arg->accept(*this);
      }
  }

  void Binder::operator()(ast::NameTy& e)
  {
    if (binder_map_ty.get(e.name_get()))
      e.def_set(binder_map_ty.get(e.name_get()));
    else if (e.name_get() != "int" && e.name_get() != "string")
      error_ << misc::error::error_type::bind << e.location_get()
             << ": undeclared type: " << e.name_get() << "\n";
  }

  void Binder::operator()(ast::VarChunk& e) { chunk_visit(e); }
  void Binder::operator()(ast::FunctionChunk& e) { chunk_visit(e); }

  void Binder::operator()(ast::TypeChunk& e) { chunk_visit(e); }
  void Binder::operator()(ast::ChunkList& e) { super_type::operator()(e); }

  void Binder::operator()(ast::LetExp& e)
  {
    binder_map_var.scope_begin();
    binder_map_ty.scope_begin();
    binder_map_fun.scope_begin();
    binder_map_loops.scope_begin();

    for (auto leti : e.chunks_get())
      {
        leti->accept(*this);
      }
    e.body_get().accept(*this);

    binder_map_loops.scope_end();
    binder_map_fun.scope_end();
    binder_map_ty.scope_end();
    binder_map_var.scope_end();
  }

  void Binder::operator()(ast::WhileExp& e)
  {
    binder_map_fun.scope_begin();
    binder_map_var.scope_begin();
    binder_map_ty.scope_begin();
    binder_map_loops.put("loop", &e);

    e.test_get().accept(*this);
    e.body_get().accept(*this);

    binder_map_loops.scope_end();
    binder_map_fun.scope_end();
    binder_map_ty.scope_end();
    binder_map_var.scope_end();
  }
  void Binder::operator()(ast::ForExp& e)
  {
    binder_map_fun.scope_begin();
    binder_map_var.scope_begin();
    binder_map_ty.scope_begin();
    binder_map_loops.scope_begin();

    binder_map_loops.put("loop", &e);
    binder_map_var.put(e.vardec_get().name_get(), &e.vardec_get());
    e.vardec_get().accept(*this);
    e.hi_get().accept(*this);
    e.body_get().accept(*this);

    binder_map_loops.scope_end();
    binder_map_fun.scope_end();
    binder_map_ty.scope_end();
    binder_map_var.scope_end();
  }

  void Binder::operator()(ast::BreakExp& e)
  {
    if (binder_map_loops.get("loop"))
      e.def_set(binder_map_loops.get("loop"));
    else
      error_ << misc::error::error_type::bind << e.location_get()
             << " `break' outside any loop\n";
  }
} // namespace bind
