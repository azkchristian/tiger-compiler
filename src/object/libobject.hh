/**
 ** \file object/libobject.hh
 ** \brief Declare functions and variables exported by object module.
 */

#pragma once

#include <ast/fwd.hh>
#include <misc/error.hh>
#include <object/binder.hh>
#include <object/fwd.hh>

namespace object
{
  /*-------.
  | Bind.  |
  `-------*/

  // FIXED
  misc::error bindings_compute(ast::Ast& tree);
  misc::error types_compute(ast::Ast& tree);
} // namespace object

#include <object/libobject.hxx>
