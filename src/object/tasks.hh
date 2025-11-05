/**
 ** \file object/tasks.hh
 ** \brief Object module related tasks.
 */

#pragma once

#include <task/libtask.hh>

namespace object::tasks
{
  TASK_GROUP("Object");

  /// Enable object extensions.
  BOOLEAN_TASK_DECLARE("o|object",
                       "enable object extensions",
                       enable_object_extensions_p,
                       "");

  /// Parse the input file, allowing objects.
  TASK_DECLARE("object-parse",
               "parse a file, allowing objects",
               object_parse,
               "object parse");

  // FIXED
  // Bind the input file, allowing objects.
  TASK_DECLARE("object-bindings-compute",
               "Bind the name uses to their definitions,"
               " allowing objects.",
               object_bindings_compute,
               "object_parse");

  //Type object
  TASK_DECLARE("object-types-compute",
               "Compute and checks type,allowing objects",
               object_types_compute,
               "object_binding_compute");

} // namespace object::tasks
