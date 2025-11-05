/**
 ** \file ast/pretty-printer.hh
 ** \brief Declaration of ast::PrettyPrinter.
 */

#pragma once

#include <ast/default-visitor.hh>
#include <ast/object-visitor.hh>

namespace ast
{
  /// Visit an Ast and print the content of each node.
  class PrettyPrinter
    : virtual public DefaultConstVisitor
    , virtual public ObjectConstVisitor
  {
  public:
    using super_type = DefaultConstVisitor;
    // Import overloaded virtual functions.
    using super_type::operator();

    /// Build to print on \a ostr.
    PrettyPrinter(std::ostream& ostr);

    /// Visit methods.
    // FIXED
    void operator()(const ArrayExp&) override;
    void operator()(const ArrayTy&) override;
    void operator()(const AssignExp&) override;
    void operator()(const BreakExp&) override;
    void operator()(const CallExp&) override;
    void operator()(const CastExp&) override;
    void operator()(const ChunkList&) override;
    void operator()(const ClassTy&) override;
    void operator()(const Field&) override;
    void operator()(const FieldInit&) override;
    void operator()(const FieldVar&) override;
    void operator()(const ForExp&) override;
    void operator()(const FunctionDec&) override;
    void operator()(const IfExp&) override;
    void operator()(const IntExp&) override;
    void operator()(const LetExp&) override;
    void operator()(const MethodCallExp&) override;
    void operator()(const MethodDec&) override;
    void operator()(const NameTy&) override;
    void operator()(const NilExp&) override;
    void operator()(const ObjectExp&) override;
    void operator()(const OpExp&) override;
    void operator()(const RecordExp&) override;
    void operator()(const RecordTy&) override;
    void operator()(const SeqExp&) override;
    void operator()(const SimpleVar&) override;
    void operator()(const StringExp&) override;
    void operator()(const SubscriptVar&) override;
    void operator()(const TypeDec&) override;
    void operator()(const VarDec&) override;
    void operator()(const WhileExp&) override;

  private:
    // Factor pretty-printing of RecordExp and RecordTy.
    template <typename RecordClass> void print_record(const RecordClass& e);

    // Whether we are in a ast::ClassTy.
    bool within_classty_p_ = false;

  protected:
    /// The stream to print on.
    std::ostream& ostr_;
  };

} // namespace ast
