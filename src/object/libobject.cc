/**
 ** \file object/libobject.cc
 ** \brief Define exported object functions.
 */

// FIXED
#include <object/libobject.hh>
#include <object/type-checker.hh>

namespace object
{
  /*-------.
  | Bind.  |
  `-------*/

  // FIXED
  misc::error bindings_compute(ast::Ast& tree)
  {
    Binder object_bindings_compute;
    object_bindings_compute(tree);
    return object_bindings_compute.error_get();
  }

  misc::error types_compute(ast::Ast& tree)
  {
    TypeChecker object_types_compute;
    object_types_compute(tree);
    return object_types_compute.error_get();
  }

} // namespace object
