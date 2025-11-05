/**
 ** \file ast/pretty-printer.cc
 ** \brief Implementation of ast::PrettyPrinter.
 */

#include <ast/all.hh>
#include <ast/libast.hh>
#include <ast/pretty-printer.hh>
#include <misc/escape.hh>
#include <misc/indent.hh>
#include <misc/separator.hh>
#include <type/class.hh>
#include "ast/chunk-list.hh"

namespace ast
{
  // Anonymous namespace: these functions are private to this file.
  namespace
  {
    /// Output \a e on \a ostr.
    inline std::ostream& operator<<(std::ostream& ostr, const Escapable& e)
    {
      if (escapes_display(ostr) && e.escape_get()
          // FIXED
      )
        ostr << "/* escaping */ ";

      return ostr;
    }

    /// \brief Output \a e on \a ostr.
    ///
    /// Used to factor the output of the name declared,
    /// and its possible additional attributes.
    inline std::ostream& operator<<(std::ostream& ostr, const Dec& e)
    {
      ostr << e.name_get();
      if (bindings_display(ostr))
        ostr << " /* " << &e << " */";
      return ostr;
    }
  } // namespace

  PrettyPrinter::PrettyPrinter(std::ostream& ostr)
    : ostr_(ostr)
  {}

  // FIXED: Some code was deleted here.
  void PrettyPrinter::operator()(const ArrayExp& e)
  {
    ostr_ << e.type_name_get() << "[" << e.size_get() << "]"
          << " of " << e.init_get();
  }

  void PrettyPrinter::operator()(const ArrayTy& e)
  {
    ostr_ << "array of " << e.base_type_get();
  }

  void PrettyPrinter::operator()(const AssignExp& e)
  {
    ostr_ << e.var_get() << " := " << e.exp_get();
  }

  void PrettyPrinter::operator()(const BreakExp& e)
  {
    ostr_ << "break";
    if (bindings_display(ostr_))
      ostr_ << " /* " << e.def_get() << " */";
    ;
  }

  void PrettyPrinter::operator()(const CallExp& e)
  {
    // potential address print for call cad e.def_get()
    ostr_ << e.name_get();
    if (bindings_display(ostr_))
      ostr_ << " /* " << e.def_get() << " */";
    ostr_ << "(";
    ostr_ << misc::separate(e.args_get(), ", ");
    ostr_ << ")";
  }

  void PrettyPrinter::operator()(const CastExp& e)
  {
    ostr_ << "_cast(" << e.exp_get() << ", " << e.ty_get() << ')';
  }

  void PrettyPrinter::operator()(const ClassTy& e)
  {
    ostr_ << "class ";
    ostr_ << "extends " << e.super_get();

    ostr_ << " {" << misc::incendl << e.chunks_get() << misc::decendl << "}";
  }

  void PrettyPrinter::operator()(const Field& e)
  {
    ostr_ << e.name_get() << " : " << e.type_name_get();
  }

  void PrettyPrinter::operator()(const FieldInit& e)
  {
    ostr_ << e.name_get() << " = " << e.init_get();
  }

  void PrettyPrinter::operator()(const FieldVar& e)
  {
    ostr_ << e.var_get() << "." << e.name_get();
  }

  void PrettyPrinter::operator()(const ForExp& e)
  {
    //Escapable ?
    ostr_ << "for ";
    ostr_ << static_cast<const ast::Dec&>(e.vardec_get())
          << " := " << *e.vardec_get().init_get();
    ostr_ << " to " << e.hi_get() << " do " << misc::incendl << e.body_get()
          << misc::decendl;
  }

  void PrettyPrinter::operator()(const FunctionDec& e)
  {
    auto body = e.body_get();
    if (body == nullptr)
      ostr_ << "primitive ";
    else
      {
        ostr_ << "function ";
      }
    ostr_ << static_cast<const ast::Dec&>(e);
    ostr_ << "(";
    auto size = e.formals_get().decs_get().size();
    if (size > 0)
      {
        std::size_t i = 0;
        while (i < size)
          {
            ostr_ << static_cast<const ast::Escapable&>(
              *e.formals_get().decs_get()[i]);
            ostr_ << static_cast<const ast::Dec&>(
              *e.formals_get().decs_get()[i]);
            ostr_ << " : " << *e.formals_get().decs_get()[i]->type_name_get();
            if (i != size - 1)
              ostr_ << ", ";
            i++;
          }
      }

    ostr_ << ")";
    if (e.result_get())
      ostr_ << " : " << e.result_get()->name_get();

    if (body != nullptr)
      ostr_ << " = " << misc::incendl << *body;

    if (body == nullptr)
      ostr_ << misc::iendl;
  }

  void PrettyPrinter::operator()(const IfExp& e)
  {
    ostr_ << "if " << e.test_get() << " then" << misc::incendl
          << e.thenclause_get() << misc::decendl;
    ostr_ << "else" << misc::incendl << e.elseclause_get() << misc::decendl;
  }

  void PrettyPrinter::operator()(const IntExp& e) { ostr_ << e.value_get(); }

  void PrettyPrinter::operator()(const LetExp& e)
  {
    ostr_ << "let" << misc::incendl << e.chunks_get() << misc::decendl << "in"
          << misc::incendl << e.body_get() << misc::decendl << "end";
  }

  void PrettyPrinter::operator()(const MethodCallExp& e)
  {
    ostr_ << e.object_get() << "." << e.name_get();
  }

  void PrettyPrinter::operator()(const MethodDec& e)
  {
    ostr_ << "method " << static_cast<const ast::Dec&>(e) << "("
          << e.formals_get() << ")";
    if (e.result_get())
      ostr_ << ": " << *e.result_get();

    ostr_ << " = "
          << "(" << misc::incendl << *e.body_get() << misc::decendl << ")";
  }

  void PrettyPrinter::operator()(const NameTy& e)
  {
    ostr_ << e.name_get();
    if (bindings_display(ostr_))
      ostr_ << " /* " << e.def_get() << " */";
  }

  void PrettyPrinter::operator()(const NilExp&) { ostr_ << "nil"; }

  void PrettyPrinter::operator()(const ObjectExp& e)
  {
    ostr_ << "new " << e.type_name_get();
  }

  void PrettyPrinter::operator()(const OpExp& e)
  {
    ostr_ << e.left_get() << " " << str(e.oper_get()) << " " << e.right_get();
  }

  void PrettyPrinter::operator()(const RecordExp& e)
  {
    //ostr_ << "rec {" << misc::separate(e.fields_get(), ", ") << "}";
    ostr_ << e.type_name_get() << "{" << misc::separate(e.fields_get(), ", ")
          << "}";
  }

  void PrettyPrinter::operator()(const RecordTy& e)
  {
    ostr_ << "{" << misc::separate(e.fields_get(), ", ") << "}";
  }

  void PrettyPrinter::operator()(const SeqExp& e)
  {
    auto size = e.exps_get().size();
    if (size == 0)
      ostr_ << "()";
    else
      {
        ostr_ << "(";
        if (size == 1)
          ostr_ << misc::incindent;
        else
          ostr_ << misc::incendl;
        for (auto p = e.exps_get().begin(); p != e.exps_get().end(); ++p)
          {
            if (p != e.exps_get().begin())
              ostr_ << ";" << misc::iendl;
            ostr_ << **p;
          }
        if (size == 1)
          ostr_ << misc::decindent;
        else
          ostr_ << misc::decendl;
        ostr_ << ")" << misc::iendl;
      }
  }

  void PrettyPrinter::operator()(const SimpleVar& e)
  {
    if (e.def_get() != nullptr)
      ostr_ << static_cast<const ast::Dec&>(*e.def_get());
    else
      ostr_ << e.name_get();
  }

  void PrettyPrinter::operator()(const StringExp& e)
  {
    ostr_ << '"' << e.value_get() << '"';
  }

  /* Foo[10]. */
  void PrettyPrinter::operator()(const SubscriptVar& e)
  {
    ostr_ << e.var_get() << '[' << misc::incindent << e.index_get()
          << misc::decindent << ']';
  }

  void PrettyPrinter::operator()(const TypeDec& e)
  {
    ostr_ << "type " << static_cast<const ast::Dec&>(e) << " = " << e.ty_get()
          << misc::iendl;
  }

  void PrettyPrinter::operator()(const VarDec& e)
  {
    ostr_ << "var " << static_cast<const ast::Escapable&>(e)
          << static_cast<const ast::Dec&>(e);
    if (e.type_name_get())
      ostr_ << " : " << *e.type_name_get();
    if (e.init_get())
      ostr_ << " := " << *e.init_get();
    ostr_ << misc::iendl;
  }

  void PrettyPrinter::operator()(const WhileExp& e)
  {
    ostr_ << "while ";
    if (bindings_display(ostr_))
      ostr_ << "/* " << &e << " */ ";
    ostr_ << e.test_get() << " do" << misc::incendl << "(" << misc::iendl
          << e.body_get() << misc::decindent << ")";
  }

  void PrettyPrinter::operator()(const ChunkList& e)
  {
    ostr_ << misc::separate(e, misc::iendl);
  }

} // namespace ast
