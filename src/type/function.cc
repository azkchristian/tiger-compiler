/**
 ** \file type/function.cc
 ** \brief Implementation for type/function.hh.
 */

#include <ostream>
#include <ranges>

#include <type/function.hh>
#include <type/visitor.hh>

namespace type
{
  Function::Function(const Record* formals, const Type& result)
    : result_(result)
  {
    precondition(formals);

    formals_ = formals;
  }

  Function::~Function() { delete formals_; }

  void Function::accept(ConstVisitor& v) const { v(*this); }

  void Function::accept(Visitor& v) { v(*this); }

  // FIXED
  bool Function::compatible_with(const Type& other) const
  {
    try
      {
        auto p = dynamic_cast<const Function&>(other);
        return true;
      }
    catch (const std::bad_cast& e)
      {
        return false;
      }
  }

} // namespace type
