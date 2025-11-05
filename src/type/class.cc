/**
 ** \file type/class.cc
 ** \brief Implementation for type/class.hh.
 */

#include <ostream>

#include <misc/algorithm.hh>
#include <type/class.hh>
#include <type/visitor.hh>

namespace type
{
  Class::Class(const Class* super)
    : Type()
    , super_(super)
  {}

  void Class::accept(ConstVisitor& v) const { v(*this); }

  void Class::accept(Visitor& v) { v(*this); }

  const Type* Class::attr_type(misc::symbol key) const
  {
    // FIXED
    for (const Class* cur = this; cur; cur = cur->super_get())
      {
        const Attribute* attr = cur->attr_find(key);
        if (attr)
          {
            return &attr->type_get();
          }
      }
    return nullptr;
  }

  const Type* Class::meth_type(misc::symbol key) const
  {
    // FIXED
    for (const Class* cur = this; cur; cur = cur->super_get())
      {
        const Method* meth = cur->owned_meth_find(key);
        if (meth)
          return &meth->type_get();
      }
    return nullptr;
  }

  // FIXED (Find common super class).
  const Class* Class::common_root(const Class& other) const
  {
    std::set<const Class*> bases;
    auto a = this->super_get();
    auto b = other.super_get();
    while (true)
      {
        if (!bases.insert(a).second)
          return a;
        if (!bases.insert(b).second)
          return b;
        a = a->super_get();
        b = b->super_get();
      }
  }

  // FIXED (Super class soundness test).
  bool Class::sound() const
  {
    std::set<const Type*> set;
    auto it = this;
    while (it)
      {
        auto res = set.insert(it);
        if (!res.second)
          return false;
        it = dynamic_cast<const Class*>(it->super_);
      }
    return true;
  }

  // FIXED (Special implementation of "compatible_with" for Class).
  bool Class::compatible_with(const Type& other) const
  {
    try
      {
        auto p = dynamic_cast<const Class&>(other);
        return true;
      }
    catch (const std::bad_cast& e)
      {
        return false;
      }
  }

  const Class& Class::object_instance()
  {
    // FIXED
    static Class cl;
    return cl;
  }

} // namespace type
