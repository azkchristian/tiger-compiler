/**
 ** \file type/builtin-types.hh
 ** \brief The classes Int, String, Void.
 */
#pragma once

#include <misc/singleton.hh>
#include <type/fwd.hh>
#include <type/type.hh>

namespace type
{
  // FIXED
  class Int
    : public misc::Singleton<Int>
    , public Type
  {
  private:
    Int() = default;

  public:
    friend misc::Singleton<Int>;
    Int(const Int&) = delete;
    Int& operator=(const Int&) = delete;
    /// Accept a const visitor \a v.
    void accept(ConstVisitor& v) const override;
    /// Accept a non-const visitor \a v.
    void accept(Visitor& v) override;
  };

  class String
    : public misc::Singleton<String>
    , public Type
  {
  private:
    String() = default;

  public:
    friend misc::Singleton<String>;
    String(const String&) = delete;
    String& operator=(const String&) = delete;
    /// Accept a const visitor \a v.
    void accept(ConstVisitor& v) const override;
    /// Accept a non-const visitor \a v.
    void accept(Visitor& v) override;
  };

  class Void
    : public misc::Singleton<Void>
    , public Type
  {
  private:
    Void() = default;

  public:
    friend misc::Singleton<Void>;
    Void(const Void&) = delete;
    Void& operator=(const Void&) = delete;
    /// Accept a const visitor \a v.
    void accept(ConstVisitor& v) const override;
    /// Accept a non-const visitor \a v.
    void accept(Visitor& v) override;
  };
} // namespace type
