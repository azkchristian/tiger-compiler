/**
 ** \file bind/tasks.hh
 ** \brief Bind module related tasks.
 */

// FIXED: Some code was deleted here.

#pragma once

#include <task/libtask.hh>

namespace bind::tasks
{

  TASK_GROUP("4. Binding");

  //  Make sure bindings are compute
  DISJUNCTIVE_TASK_DECLARE(
    "bound",
    "Make sure bindings (regular or taking overloading or objects"
    " constructs into account) are computed.",
    "bindings_compute");

  // Compute binding
  TASK_DECLARE("b|bindings-compute",
               "Bind the name uses to their definitions (objects forbidden).",
               bindings_compute,
               "parse");

  /// Display binding
  TASK_DECLARE("B|bindings-display",
               "Enable the bindings display in the next --ast-display"
               " invocation. This option does not imply --bindings-compute",
               bindings_display,
               "parse");

  TASK_DECLARE("rename",
               "Rename identifiers (objects forbidden).",
               renamer_compute,
               "bindings_compute");

} // namespace bind::tasks
