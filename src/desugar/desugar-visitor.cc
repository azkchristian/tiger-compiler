/**
 ** \file desugar/desugar-visitor.cc
 ** \brief Implementation of desugar::DesugarVisitor.
 */

#include <ast/all.hh>
#include <ast/libast.hh>
#include <desugar/desugar-visitor.hh>
#include <misc/algorithm.hh>
#include <misc/symbol.hh>
#include <parse/libparse.hh>
#include <parse/tweast.hh>

namespace desugar
{
  DesugarVisitor::DesugarVisitor(bool desugar_for_p, bool desugar_string_cmp_p)
    : super_type()
    , desugar_for_p_(desugar_for_p)
    , desugar_string_cmp_p_(desugar_string_cmp_p)
  {}

  /*-----------------------------.
  | Desugar string comparisons.  |
  `-----------------------------*/
  void DesugarVisitor::operator()(const ast::OpExp& e)
  {
    // FIXED
    const auto left = recurse(e.left_get());
    const auto right = recurse(e.right_get());
    parse::Tweast tweast;

    if (e.oper_get() == ast::OpExp::Oper::add)
      {
        tweast << "concat(" << left << ", " << right << ")";
      }
    else if (e.oper_get() == ast::OpExp::Oper::eq)
      {
        tweast << "streq(" << left << ", " << right << ")";
      }
    else if (e.oper_get() == ast::OpExp::Oper::lt)
      {
        tweast << "strcmp(" << left << ", " << right << ") < 0";
      }
    else if (e.oper_get() == ast::OpExp::Oper::gt)
      {
        tweast << "stcmp(" << left << ", " << right << ") > 0";
      }
    else if (e.oper_get() == ast::OpExp::Oper::ne)
      {
        tweast << "stcmp(" << left << ", " << right << ") <> 0";
      }
    else if (e.oper_get() == ast::OpExp::Oper::le)
      {
        tweast << "stcmp(" << left << ", " << right << ") <= 0";
      }
    else if (e.oper_get() == ast::OpExp::Oper::ge)
      {
        tweast << "stcmp(" << left << ", " << right << ") >= 0";
      }
    else
      {
        super_type::operator()(e);
        return;
      }

    ast::Exp* res = parse::parse(tweast);
    result_ = res;
  }

  /*----------------------.
  | Desugar `for' loops.  |
  `----------------------*/

  /*<<-
    Desugar `for' loops as `while' loops:

       for i := lo to hi do
         body

     is transformed as:

       let
         var _lo := lo
         var _hi := hi
         var i := _lo
       in
         if i <= _hi then
           while 1 do
             (
               body;
               if i = _hi then
                 break;
               i := i + 1
             )
       end

     Notice that:

     - a `_hi' variable is introduced so that `hi' is evaluated only
       once;

     - a `_lo' variable is introduced to prevent `i' from being in the
       scope of `_hi';

     - a first test is performed before entering the loop, so that the
       loop condition becomes `i < _hi' (instead of `i <= _hi'); this
       is done to prevent overflows on INT_MAX.
       ->>*/

  void DesugarVisitor::operator()(const ast::ForExp& e)
  {
    // FIXED
    parse::Tweast tweast;

    tweast << "let\n"
           << "var low_bound := " << *e.vardec_get().init_get() << "\n"
           << "var high_bound := " << e.hi_get() << "\n"
           << "var " << e.vardec_get().name_get() << ":= low_bound"
           << "\n"

           << "in\n while 1 do\n(" << e.body_get() << ";\n"
           << "if " << e.vardec_get().name_get()
           << " = high_bound\nthen break\nelse ();\n"
           << e.vardec_get().name_get() << " := " << e.vardec_get().name_get()
           << " + 1\n)\nend\n";

    ast::Exp* res = parse::parse(tweast);
    result_ = res;
  }

} // namespace desugar
