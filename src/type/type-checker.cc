/**
 ** \file type/type-checker.cc
 ** \brief Implementation for type/type-checker.hh.
 */

#include <memory>
#include <ranges>

#include <ast/all.hh>
#include <type/type-checker.hh>
#include <type/types.hh>
#include "record.hh"
#include "type-checker.hh"

namespace type
{
  TypeChecker::TypeChecker()
    : super_type()
    , error_()
  {}

  const Type* TypeChecker::type(ast::Typable& e)
  {
    // FIXED
    if (!e.type_get())
      e.accept(*this);
    return e.type_get();
  }

  const Record* TypeChecker::type(const ast::fields_type& e)
  {
    // FIXED
    auto res = new Record;
    for (const auto& field : e)
      res->field_add(field->name_get(), *type(field->type_name_get()));

    return res;
  }

  const Record* TypeChecker::type(const ast::VarChunk& e)
  {
    auto res = new Record;
    for (const auto& var : e)
      res->field_add(var->name_get(), *type(*var));

    return res;
  }

  const misc::error& TypeChecker::error_get() const { return error_; }

  /*-----------------.
  | Error handling.  |
  `-----------------*/

  void TypeChecker::error(const ast::Ast& ast, const std::string& msg)
  {
    error_ << misc::error::error_type::type << ast.location_get() << ": " << msg
           << std::endl;
  }

  void TypeChecker::type_mismatch(const ast::Ast& ast,
                                  const std::string& exp1,
                                  const Type& type1,
                                  const std::string& exp2,
                                  const Type& type2)
  {
    error_ << misc::error::error_type::type << ast.location_get()
           << ": type mismatch" << misc::incendl << exp1 << " type: " << type1
           << misc::iendl << exp2 << " type: " << type2 << misc::decendl;
  }

  void TypeChecker::check_types(const ast::Ast& ast,
                                const std::string& exp1,
                                const Type& type1,
                                const std::string& exp2,
                                const Type& type2)
  {
    // FIXED
    if (!type1.compatible_with(type2))
      type_mismatch(ast, exp1, type1, exp2, type2);

    // If any of the type is Nil, set its `record_type_` to the other type.
    if (!error_)
      {
        // FIXED
        auto t1 = dynamic_cast<const Nil*>(&type1);

        if (t1)
          t1->record_type_set(type2);

        auto t2 = dynamic_cast<const Nil*>(&type2);

        if (t2)
          t2->record_type_set(type1);
      }
  }

  void TypeChecker::check_types(const ast::Ast& ast,
                                const std::string& exp1,
                                ast::Typable& type1,
                                const std::string& exp2,
                                ast::Typable& type2)
  {
    // Ensure evaluation order.
    type(type1);
    type(type2);
    // FIXED
    if (!type1.type_get()->compatible_with(*type2.type_get()))
      type_mismatch(ast, exp1, *type1.type_get(), exp2, *type2.type_get());
  }

  /*--------------------------.
  | The core of the visitor.  |
  `--------------------------*/

  /*-----------------.
  | Visiting /Var/.  |
  `-----------------*/

  void TypeChecker::operator()(ast::SimpleVar& e)
  {
    // FIXED
    if (e.def_get())
      {
        type_default(e, type(*e.def_get()));
      }
    else
      {
        if (e.name_get() == "string")
          type_default(e, &String::instance());
        else if (e.name_get() == "int")
          type_default(e, &Int::instance());
        else
          type_default(e, &Void::instance());
      }
  }

  // FIXED
  void TypeChecker::operator()(ast::FieldVar& e)
  {
    //check if dynamic_cast did not fail ?
    auto rec = dynamic_cast<const Record*>(type(e.var_get()));
    if (!rec)
      {
        error_ << misc::error::error_type::type << " no record \n";
        type_default(e, &Void::instance());
      }
    else
      {
        if (rec->field_type(e.name_get()))
          type_default(e, rec->field_type(e.name_get()));
        else
          type_default(e, &Void::instance());
      }
  }

  void TypeChecker::operator()(ast::SubscriptVar& e)
  {
    type(e.index_get());
    check_type(e.index_get(), "int accessor \n", Int::instance());
    auto arr = dynamic_cast<const Array*>(type(e.var_get()));
    if (!arr)
      {
        error_ << misc::error::error_type::type << " no array \n";
        type_default(e, &Void::instance());
      }
    else
      type_default(e, &arr->base_type_get());
  }

  /*-----------------.
  | Visiting /Exp/.  |
  `-----------------*/

  // Literals.
  void TypeChecker::operator()(ast::NilExp& e)
  {
    auto nil_ptr = std::make_unique<Nil>();
    type_default(e, nil_ptr.get());
    created_type_default(e, nil_ptr.release());
  }

  void TypeChecker::operator()(ast::IntExp& e)
  {
    // FIXED
    e.type_set(&Int::instance());
  }

  void TypeChecker::operator()(ast::StringExp& e)
  {
    // FIXED
    e.type_set(&String::instance());
  }

  // Complex values.

  void TypeChecker::operator()(ast::RecordExp& e)
  {
    // FIXED - to modify !!
    auto ty = type(e.type_name_get());
    auto name =
      dynamic_cast<const Named*>(e.type_name_get().def_get()->type_get());
    if (!name)
      {
        error_ << misc::error::error_type::type
               << "name of the record not found\n";
        type_default(e, &Void::instance());
        return;
      }
    auto rec = dynamic_cast<const Record*>(&name->type_get()->actual());

    if (!rec)
      {
        error_ << misc::error::error_type::type << "not a record \n";
        type_default(e, &Void::instance());
        return;
      }

    else if (rec->fields_get().size() != e.fields_get().size())
      {
        error_ << misc::error::error_type::type
               << "size of parameters not the same\n";
      }
    else
      {
        size_t i = 0;
        while (i < rec->fields_get().size())
          {
            auto ty = type(e.fields_get().at(i)->init_get());
            auto& ty2 = rec->fields_get().at(i).type_get();
            check_types(e, "actual params", ty2, "expected param ", *ty);
            i++;
          }
      }
    type_default(e, rec);
  }

  void TypeChecker::operator()(ast::OpExp& e)
  {
    // FIXED - to modify !!
    check_types(e, "left type ", *type(e.left_get()),
                "right type: ", *type(e.right_get()));
    if (error_)
      {
        type_default(e, &Void::instance());
        return;
      }
    // int
    if (dynamic_cast<const Int*>(e.left_get().type_get()))
      {
        type_default(e, &Int::instance());
      }
    //record
    else if (dynamic_cast<const Record*>(e.left_get().type_get()))
      {
        if (e.oper_get() == ast::OpExp::Oper::eq
            || e.oper_get() == ast::OpExp::Oper::ne)
          {
            type_default(e, &Int::instance());
          }
        else
          {
            error_ << misc::error::error_type::type
                   << "error: forbidden opex\n";
            type_default(e, &Void::instance());
          }
      }
    //array
    else if (dynamic_cast<const Array*>(e.left_get().type_get()))
      {
        if (e.oper_get() == ast::OpExp::Oper::eq
            || e.oper_get() == ast::OpExp::Oper::ne)
          {
            type_default(e, &Int::instance());
          }
        else
          {
            error_ << misc::error::error_type::type
                   << "error: forbidden opex\n";
            type_default(e, &Void::instance());
          }
      }
    //string
    else if (dynamic_cast<const String*>(e.left_get().type_get()))
      {
        if (e.oper_get() == ast::OpExp::Oper::eq
            || e.oper_get() == ast::OpExp::Oper::le
            || e.oper_get() == ast::OpExp::Oper::ge
            || e.oper_get() == ast::OpExp::Oper::ne
            || e.oper_get() == ast::OpExp::Oper::lt
            || e.oper_get() == ast::OpExp::Oper::gt)
          {
            type_default(e, &Int::instance());
          }
        else
          {
            error_ << misc::error::error_type::type
                   << "error: forbidden opex\n";
            type_default(e, &Void::instance());
          }
      }

    else if (dynamic_cast<const Void*>(e.left_get().type_get()))
      {
        if (e.oper_get() == ast::OpExp::Oper::add
            || e.oper_get() == ast::OpExp::Oper::div
            || e.oper_get() == ast::OpExp::Oper::sub
            || e.oper_get() == ast::OpExp::Oper::mul)
          {
            error_ << misc::error::error_type::type
                   << "error: forbidden opex\n";
            type_default(e, &Void::instance());
          }
        else
          {
            type_default(e, &Int::instance());
          }
      }
    else
      {
        error_ << misc::error::error_type::type << "type error \n";
        type_default(e, &Void::instance());
      }
  }

  // FIXED
  void TypeChecker::operator()(ast::SeqExp& e)
  {
    //check SeqExp type (last one must be void)
    auto exps = e.exps_get();
    const Type* last_exp_type;
    for (auto exp : exps)
      {
        last_exp_type = type(*exp);
      }

    if (exps.empty())
      {
        type_default(e, &Void::instance());
      }
    else
      type_default(e, last_exp_type);
  }

  void TypeChecker::operator()(ast::ArrayExp& e)
  {
    auto size = type(e.size_get());
    auto init = type(e.init_get());
    auto arr = dynamic_cast<const Array*>(type(e.type_name_get()));
    if (arr)
      {
        error_ << misc::error::error_type::type << "not an array \n";
        type_default(e, &Void::instance());
        return;
      }
    type_default(e, arr);
    check_types(e, "array ", arr->base_type_get(), "expected ", *init);
  }

  void TypeChecker::operator()(ast::CallExp& e)
  {
    if (e.args_get().size() != e.def_get()->formals_get().decs_get().size())
      {
        error_ << misc::error::error_type::type
               << "error: number of parameters\n";
        type_default(e, &Void::instance());
      }

    for (size_t i = 0; i != e.args_get().size(); i++)
      {
        check_types(e, "call param ", *type(*e.args_get().at(i)),
                    "function param",
                    *e.def_get()->formals_get().decs_get().at(i)->type_get());
      }
    if (e.def_get()->result_get())
      {
        type_default(e, e.def_get()->result_get()->type_get());
      }
    else
      type_default(e, &Void::instance());
  }

  void TypeChecker::operator()(ast::LetExp& e)
  {
    e.chunks_get().accept(*this);
    type_default(e, type(e.body_get()));
  }

  void TypeChecker::operator()(ast::IfExp& e)
  {
    type(e.test_get());
    if (dynamic_cast<const Nil*>(e.thenclause_get().type_get()))
      {
        type_default(e, e.elseclause_get().type_get());
      }
    else
      {
        type_default(e, e.thenclause_get().type_get());
      }
  }

  void TypeChecker::operator()(ast::AssignExp& e)
  {
    type(e.exp_get());
    type(e.var_get());
    auto var = dynamic_cast<const ast::SimpleVar*>(&e.var_get());
    if (var && var_read_only_.has(var->def_get()))
      {
        error_ << misc::error::error_type::type << "readonly var\n";
      }
    check_types(e, "assigned ", e.var_get().type_get()->actual(),
                "expected: ", e.exp_get().type_get()->actual());

    type_default(e, &type::Void::instance());
  }

  void TypeChecker::operator()(ast::WhileExp& e)
  {
    // FIXED - modify !!
    type(e.test_get());
    if (!dynamic_cast<const Int*>(e.test_get().type_get()))
      {
        error_ << misc::error::error_type::type << "forbidden ! \n";
      }
    type(e.body_get());
    if (!dynamic_cast<const Void*>(e.body_get().type_get()))
      {
        error_ << misc::error::error_type::type << "forbidden ! \n";
        type_default(e, &Void::instance());
      }
    else
      {
        type_default(e, e.body_get().type_get());
      }
  }

  void TypeChecker::operator()(ast::ForExp& e)
  {
    var_read_only_.insert(&e.vardec_get());
    type(e.hi_get());
    type(e.vardec_get());
    type(e.body_get());
    if (!dynamic_cast<const Int*>(e.hi_get().type_get()))
      {
        error_ << misc::error::error_type::type << "forbidden !\n";
      }

    else if (!dynamic_cast<const Int*>(e.vardec_get().type_get()))
      {
        error_ << misc::error::error_type::type << "forbidden ! \n";
      }

    else if (!dynamic_cast<const Void*>(e.body_get().type_get()))
      {
        error_ << misc::error::error_type::type << "forbidden ! \n";
        type_default(e, &Void::instance());
        return;
      }
    type_default(e, e.body_get().type_get());
  }

  /*-----------------.
  | Visiting /Dec/.  |
  `-----------------*/

  /*------------------------.
  | Visiting FunctionChunk. |
  `------------------------*/

  void TypeChecker::operator()(ast::FunctionChunk& e)
  {
    chunk_visit<ast::FunctionDec>(e);
  }

  void TypeChecker::operator()(ast::FunctionDec&)
  {
    // We must not be here.
    unreachable();
  }

  // Store the type of this function.
  template <>
  void TypeChecker::visit_dec_header<ast::FunctionDec>(ast::FunctionDec& e)
  {
    auto fun = type(e.formals_get());

    if (!e.result_get())
      {
        auto fun_fct = new Function(fun, Void::instance());
        created_type_default(e, fun_fct);
        type_default(e, fun_fct);
      }
    else
      {
        const auto* res = type(*e.result_get());
        auto fun_fct = new Function(fun, *res);
        created_type_default(e, fun_fct);
        type_default(e, fun_fct);
      }
  }

  // Type check this function's body.
  template <>
  void TypeChecker::visit_dec_body<ast::FunctionDec>(ast::FunctionDec& e)
  {
    if (e.body_get())
      visit_routine_body<Function>(e);
  }

  /*---------------.
  | Visit VarDec.  |
  `---------------*/

  void TypeChecker::operator()(ast::VarDec& e)
  {
    // FIXED
    if (e.init_get())
      {
        auto type1 = type(*e.init_get());

        if (e.type_name_get())
          {
            auto type2 = type(*e.type_name_get());
            check_types(e, "actual type ", type1->actual(),
                        " experted: ", type2->actual());
            type_default(e, &type2->actual());
          }
        else
          {
            if (dynamic_cast<const Nil*>(type1))
              {
                error_ << misc::error::error_type::type
                       << "NIL vardec forbidden\n";
                type_default(e, &Int::instance());
              }
            type_default(e, &type1->actual());
          }
      }
    else
      {
        type_default(e, &type(*e.type_name_get())->actual());
      }
  }

  /*--------------------.
  | Visiting TypeChunk. |
  `--------------------*/

  void TypeChecker::operator()(ast::TypeChunk& e)
  {
    chunk_visit<ast::TypeDec>(e);
  }

  void TypeChecker::operator()(ast::TypeDec&)
  {
    // We must not be here.
    unreachable();
  }

  // Store this type.
  template <> void TypeChecker::visit_dec_header<ast::TypeDec>(ast::TypeDec& e)
  {
    // We only process the head of the type declaration, to set its
    // name in E.  A declaration has no type in itself; here we store
    // the type declared by E.
    // FIXED
    auto ty = new Named(e.name_get());
    created_type_default(e, ty);
    type_default(e, ty);
  }

  // Bind the type body to its name.
  template <> void TypeChecker::visit_dec_body<ast::TypeDec>(ast::TypeDec& e)
  {
    // FIXED
    auto ty = type(e.ty_get());
    auto named = dynamic_cast<const Named*>(e.type_get());
    type_default(*named, ty);
    if (!named->sound())
      {
        error_ << misc::error::error_type::type << "recusive type \n";
      }
  }

  /*------------------.
  | Visiting /Chunk/. |
  `------------------*/

  template <class D> void TypeChecker::chunk_visit(ast::Chunk<D>& e)
  {
    // FIXED
    // visited header
    for (auto p = e.begin(); p != e.end(); p++)
      {
        visit_dec_header<D>(**p);
      }
    // visted body
    for (auto p = e.begin(); p != e.end(); p++)
      {
        visit_dec_body<D>(**p);
      }
  }

  /*-------------.
  | Visit /Ty/.  |
  `-------------*/

  void TypeChecker::operator()(ast::NameTy& e)
  {
    // FIXED
    if (e.def_get())
      {
        auto ty = type(*e.def_get());
        type_default(e, ty);
      }
    else if (e.name_get() == "int")
      {
        type_default(e, &Int::instance());
      }
    else if (e.name_get() == "string")
      {
        type_default(e, &String::instance());
      }
  }

  void TypeChecker::operator()(ast::RecordTy& e)
  {
    // FIXED
    auto ty = type(e.fields_get());
    created_type_default(e, ty);
    type_default(e, ty);
  }

  void TypeChecker::operator()(ast::ArrayTy& e)
  {
    // FIXED
    auto ty = type(e.base_type_get());
    created_type_default(e, ty);
    type_default(e, ty);
  }

} // namespace type
