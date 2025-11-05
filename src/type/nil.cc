/**
 ** \file type/nil.cc
 ** \brief Implementation for type/nil.hh.
 */

#include <ostream>

#include <type/class.hh>
#include <type/nil.hh>
#include <type/record.hh>
#include <type/visitor.hh>

namespace type
{
  /*------.
  | Nil.  |
  `------*/

  void Nil::accept(ConstVisitor& v) const { v(*this); }

  void Nil::accept(Visitor& v) { v(*this); }

  bool Nil::compatible_with(const Type& other) const
  {
    // FIXED
    auto p = dynamic_cast<const Nil*>(&other.actual());
    if (p == nullptr)
      return true;

    return other.actual() == *this || this == &other;
  }

  const Type* Nil::record_type_get() const { return record_type_; }

  void Nil::record_type_set(const Type& type) const { record_type_ = &type; }

} // namespace type
