/**
 ** \file misc/singleton.hh
 ** \brief Generic singleton
 */

#pragma once

namespace misc
{
  template <typename T> class Singleton
  {
    // FIXED
  public:
    Singleton(Singleton& s) = delete;

    void operator=(const Singleton&) = delete;

    static T& instance()
    {
      static T o;
      return o;
    };

  protected:
    Singleton() = default;
  };

} // namespace misc
