/**
 ** \file type/record.cc
 ** \brief Implementation for type/record.hh.
 */

#include <ostream>

#include <type/builtin-types.hh>
#include <type/nil.hh>
#include <type/record.hh>
#include <type/visitor.hh>

namespace type
{
  void Record::accept(ConstVisitor& v) const { v(*this); }

  void Record::accept(Visitor& v) { v(*this); }

  // FIXED (Field manipulators).
  const Type* Record::field_type(misc::symbol key) const
  {
    for (auto field : fields_get())
      {
        if (field.name_get() == key)
          return &field.type_get();
      }
  }

  int Record::field_index(misc::symbol key) const
  {
    int i = 0;
    for (auto field : fields_get())
      {
        if (field.name_get() == key)
          return i;
        i++;
      }
  }

  // FIXED (Special implementation of "compatible_with" for Record).
  bool Record::compatible_with(const Type& other) const
  {
    auto p = dynamic_cast<const Nil*>(&other.actual());
    if (p != nullptr)
      return true;

    return this == &other || other.actual() == *this;
  }

} // namespace type
