/**
 ** \file type/array.hh
 ** \brief The class Array.
 */
#pragma once

#include <type/fwd.hh>
#include <type/type.hh>

namespace type
{
  /// Array types.
  class Array : public Type
  {
    // FIXED
  public:
    /** \name Ctor & dtor.
      ** \{
      ** \brief Construct an Array type.
      ** \param base_type array type **/
    Array(const Type* base_type);

    ~Array() = default;
    /** \} */

    /// \name Visitors entry point.
    /** \{ */
    /// Accept a const visitor \a v.
    void accept(ConstVisitor& v) const override;
    /// Accept a non-const visitor \a v.
    void accept(Visitor& v) override;

    /** \name Accessors.
      ** \{ */
    /// Return name of the base type.
    const Type& base_type_get() const;
    /** \} */

    bool compatible_with(const Type& other) const override;

  private:
    /// Name of the base type.
    const Type* base_type_;
  };

} // namespace type

#include <type/array.hxx>
