/**
 ** \file type/named.cc
 ** \brief Implementation for type/named.hh.
 */

#include <set>

#include <type/named.hh>
#include <type/visitor.hh>

namespace type
{
  Named::Named(misc::symbol name)
    : name_(name)
    , type_(nullptr)
  {}

  Named::Named(misc::symbol name, const Type* type)
    : name_(name)
    , type_(type)
  {}

  // Inherited functions
  void Named::accept(ConstVisitor& v) const
  {
    // FIXED
    v(*this);
  }

  void Named::accept(Visitor& v)
  {
    // FIXED
    v(*this);
  }

  bool Named::sound() const
  {
    // FIXED (Sound).
    std::set<const Type*> set;
    auto it = this;
    while (it)
      {
        auto res = set.insert(it);
        if (!res.second)
          return false;
        it = dynamic_cast<const Named*>(it->type_);
      }
    return true;
  }

  bool Named::compatible_with(const Type& other) const
  {
    // FIXED: (Special implementation of "compatible_with" for Named).
    return this->type_get() == &other || other.actual() == *this->type_get()
      || other.compatible_with(*(this->type_get()));
  }

} // namespace type
