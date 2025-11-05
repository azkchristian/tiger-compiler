/**
 ** \file bind/tasks.cc
 ** \brief Bind module tasks implementation.
 */

// FIXME: Some code was deleted here.
#include <ast/libast.hh>
#include <ast/tasks.hh>
#include <bind/libbind.hh>
#include <common.hh>
#include <misc/file-library.hh>
#include <object/tasks.hh>
#include "ast/chunk-list.hh"
#define DEFINE_TASKS 1
#include <bind/tasks.hh>
#undef DEFINE_TASKS

namespace bind::tasks
{
  void bindings_compute()
  {
    task_error() << bind::bindings_compute(*ast::tasks::the_program)
                 << &misc::error::exit_on_error;
  }

  void renamer_compute() { bind::renamer_compute(*ast::tasks::the_program); }

  void bindings_display() { ast::bindings_display(std::cout) = true; }
} // namespace bind::tasks
