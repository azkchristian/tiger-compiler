/**
 ** \file bind/binder.hxx
 ** \brief Inline methods of bind::Binder.
 **/

// FIXED
#include <bind/binder.hh>
#include "binder.hh"

namespace bind
{

  template <class D> void Binder::chunk_visit(ast::Chunk<D>& e)
  {
    params = std::set<misc::symbol>();
    for (auto p = e.begin(); p != e.end(); p++)
      {
        visit_dec_header<D>(**p);
      }

    for (auto p = e.begin(); p != e.end(); p++)
      {
        visit_dec_body<D>(**p);
      }
  }

  /// Check a Function declaration header.
  template <> inline void Binder::visit_dec_header(ast::FunctionDec& e)
  {
    auto inserted = params.insert(e.name_get());
    if (!inserted.second)
      {
        error_ << misc::error::error_type::bind << e.location_get()
               << ":function redefinition: " << e.name_get() << "\n";
        error_ << e.location_get() << ": first definition\n";
        return;
      }
    binder_map_fun.put(e.name_get(), &e);
  }

  /// Check a Function declaration body.
  template <> inline void Binder::visit_dec_body(ast::FunctionDec& e)
  {
    binder_map_fun.scope_begin();
    binder_map_var.scope_begin();
    binder_map_ty.scope_begin();
    binder_map_loops.scope_begin();

    std::set<misc::symbol> params_formals;
    for (auto p : e.formals_get())
      {
        auto inserted = params_formals.insert(p->name_get());
        if (!inserted.second)
          {
            error_ << misc::error::error_type::bind << p->location_get()
                   << ": redefinition: " << p->name_get() << "\n";
            error_ << p->location_get() << ": first definition\n";
            return;
          }
        binder_map_var.put(p->name_get(), &(*p));
        p->accept(*this);
      }

    if (e.body_get())
      {
        e.body_get()->accept(*this);
      }

    if (e.result_get())
      {
        e.result_get()->accept(*this);
      }

    binder_map_loops.scope_end();
    binder_map_fun.scope_end();
    binder_map_ty.scope_end();
    binder_map_var.scope_end();
  }

  template <> inline void Binder::visit_dec_header(ast::VarDec& e)
  {
    //vardec do not represent a chunk - no redefinition
    /*if (binder_map_var.get(e.name_get()))
      {
        error_ << misc::error::error_type::bind << e.location_get()
               << ": redefinition: " << e.name_get() << "\n";
        error_ << e.location_get() << ": first definition\n";
        return;
      }*/
    binder_map_var.put(e.name_get(), &e);
  }

  template <> inline void Binder::visit_dec_body(ast::VarDec& e)
  {
    if (e.init_get())
      e.init_get()->accept(*this);
    if (e.type_name_get())
      {
        e.type_name_get()->accept(*this);
      }
  }

  template <> inline void Binder::visit_dec_header(ast::TypeDec& e)
  {
    auto inserted = params.insert(e.name_get());
    if (!inserted.second)
      {
        error_ << misc::error::error_type::bind << e.location_get()
               << ": redefinition type: " << e.name_get() << "\n";
        error_ << e.location_get() << ": first definition\n";
        return;
      }
    binder_map_ty.put(e.name_get(), &e);
  }

  template <> inline void Binder::visit_dec_body(ast::TypeDec& e)
  {
    e.ty_get().accept(*this);
  }

} // namespace bind
