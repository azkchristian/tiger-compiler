/**
 ** \file bind/libbind.hh
 ** \brief Interface of the bind module.
 */

//FIXED

#pragma once

#include <ast/fwd.hh>
#include <misc/error.hh>
#include <misc/scoped-map.hh>

namespace bind
{
  misc::error bindings_compute(ast::Ast& tree);
  void renamer_compute(ast::Ast& tree);
} // namespace bind
