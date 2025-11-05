/** \file misc/scoped-map.hxx
 ** \brief Implementation of misc::scoped_map.
 */

#pragma once

#include <cstddef>
#include <sstream>
#include <stdexcept>
#include <type_traits>

#include <ranges>
#include <misc/algorithm.hh>
#include <misc/contract.hh>
#include <misc/indent.hh>

#include <stack>

#include <iostream>
#include <map>

#include <iostream>
#include <sstream>

#include <boost/lexical_cast.hpp>

#include <misc/contract.hh>
#include <misc/indent.hh>
#include <misc/map.hh>

namespace misc
{
  // OK: Some code was deleted here.
  template <typename Key, typename Data>

  scoped_map<Key, Data>::scoped_map()
  {}
  template <typename Key, typename Data>

  void scoped_map<Key, Data>::put(const Key& key, const Data& value)
  {
    lastack.top()[key] = value;
    //this->lastack.top().insert(std::pair<const Key&, const Data&>(key, value));
  }

  template <typename Key, typename Data>

  Data scoped_map<Key, Data>::get(const Key& key) const
  {
    std::stack<std::map<Key, Data>> copy(lastack);
    while (!copy.empty())
      {
        auto stock = copy.top();
        for (auto st = stock.begin(); st != stock.end(); st++)
          {
            if (st->first == key)
              {
                return st->second;
              }
          }
        copy.pop();
      }
    return 0;
  }
  template <typename Key, typename Data>

  std::ostream& scoped_map<Key, Data>::dump(std::ostream& ostr) const
  {
    std::stack<std::map<Key, Data>> copy(lastack);

    ostr << "This is la Stack de Map" << std::endl;
    int nb = 1;
    while (!copy.empty())
      {
        std::map<Key, Data> stock = copy.top();
        ostr << '\t' << "Scope " << nb << ": " << std::endl;
        for (auto st = stock.begin(); st != stock.end(); ++st)
          {
            ostr << '\t' << '\t' << "Key = " << st->first
                 << " <><><><><> Value = " << st->second << std::endl;
          }
        nb++;
        copy.pop();
      }
    return ostr;
  }
  template <typename Key, typename Data>

  void scoped_map<Key, Data>::scope_begin()
  {
    std::map<Key, Data> first;
    lastack.push(first);
  }
  template <typename Key, typename Data>

  void scoped_map<Key, Data>::scope_end()
  {
    if (lastack.size() != 0)
      {
        lastack.pop();
      }
  }
  template <typename Key, typename Data>

  inline std::ostream& operator<<(std::ostream& ostr,
                                  const scoped_map<Key, Data>& tbl)
  {
    return tbl.dump(ostr);
  }

} // namespace misc
