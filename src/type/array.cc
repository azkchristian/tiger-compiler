/**
 ** \file type/array.cc
 ** \brief Implementation for type/array.hh.
 */

#include "array.hh"
#include <type/array.hh>
#include <type/visitor.hh>

namespace type
{
  // FIXED
  Array::Array(const Type* base_type)
    : base_type_(base_type)
  {}

  void Array::accept(ConstVisitor& v) const { v(*this); }

  void Array::accept(Visitor& v) { v(*this); }

  bool Array::compatible_with(const Type& other) const
  {
    try
      {
        auto p = dynamic_cast<const Array&>(other);
        return true;
      }
    catch (const std::bad_cast& e)
      {
        return false;
      }
  }

} // namespace type
