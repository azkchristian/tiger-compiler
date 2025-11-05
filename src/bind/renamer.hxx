/**
 ** \file bind/renamer.hxx
 ** \brief Template methods of bind::Renamer.
 */

#pragma once

#include <bind/renamer.hh>

namespace bind
{
  // FIXED

  template <class E, class Def> void Renamer::visit(E& e, const Def* def)
  {
    // FIXED

    // cast in case that is a primitive that needs to be checked
    auto p = dynamic_cast<const ast::FunctionDec*>(def);
    if (!def || def->name_get() == "_main" || (p && p->body_get() == nullptr))
      return;

    for (auto it = table_.begin(); it != table_.end(); it++)
      {
        if (it->second == def->name_get())
          {
            e.name_set(it->second);
            return;
          }
      }

    auto fin = def->name_get().fresh(def->name_get());
    e.name_set(fin);
    auto in = dynamic_cast<const ast::Dec*>(def);
    table_.insert(std::make_pair(in, fin));
  }
} // namespace bind