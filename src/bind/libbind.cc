/**
 ** \file bind/libbind.cc
 ** \brief Define exported bind functions.
 */

// FIXED

#include <bind/binder.hh>
#include <bind/libbind.hh>
#include <bind/renamer.hh>

namespace bind
{
  misc::error bindings_compute(ast::Ast& tree)
  {
    Binder bindings_compute;
    bindings_compute(tree);
    if (bindings_compute.error_get().status_get()
        != misc::error::error_type::success)
      {
        return bindings_compute.error_get();
      }
    return misc::error();
  }

  void renamer_compute(ast::Ast& tree)
  {
    Renamer renamer_compute;
    renamer_compute(tree);
  }
} // namespace bind
