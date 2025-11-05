                                                                // -*- C++ -*-
%require "3.8"
%language "c++"
// Set the namespace name to `parse', instead of `yy'.
%define api.prefix {parse}
%define api.namespace {parse}
%define api.parser.class {parser}
%define api.value.type variant
%define api.token.constructor

// We use a GLR parser because it is able to handle Shift-Reduce and
// Reduce-Reduce conflicts by forking and testing each way at runtime. GLR
// permits, by allowing few conflicts, more readable and maintainable grammars.
%glr-parser
%skeleton "glr2.cc"

// In TC, we expect the GLR to resolve one Shift-Reduce and zero Reduce-Reduce
// conflict at runtime. Use %expect and %expect-rr to tell Bison about it.
// FIXED
%expect 0
%expect-rr 0

%define parse.error verbose
%defines
%debug
// Prefix all the tokens with TOK_ to avoid colisions.
%define api.token.prefix {TOK_}

/* We use pointers to store the filename in the locations.  This saves
   space (pointers), time (no deep copy), but leaves the problem of
   deallocation.  This would be a perfect job for a misc::symbol
   object (passed by reference), however Bison locations require the
   filename to be passed as a pointer, thus forcing us to handle the
   allocation and deallocation of this object.

   Nevertheless, all is not lost: we can still use a misc::symbol
   object to allocate a flyweight (constant) string in the pool of
   symbols, extract it from the misc::symbol object, and use it to
   initialize the location.  The allocated data will be freed at the
   end of the program (see the documentation of misc::symbol and
   misc::unique).  */
%define api.filename.type {const std::string}
%locations

/*---------------------.
| Support for tokens.  |
`---------------------*/
%code requires
{
#include <string>
#include <misc/algorithm.hh>
#include <misc/separator.hh>
#include <misc/symbol.hh>
#include <parse/fwd.hh>

  // Pre-declare parse::parse to allow a ``reentrant'' parsing within
  // the parser.
  namespace parse
  {
    ast_type parse(Tweast& input);
  }
}

// The parsing context.
%param { ::parse::TigerDriver& td }
%parse-param { ::parse::Lexer& lexer }

%printer { yyo << $$; } <int> <std::string> <misc::symbol>;

%token <std::string>    STRING "string"
%token <misc::symbol>   ID     "identifier"
%token <int>            INT    "integer"


/*--------------------------------.
| Support for the non-terminals.  |
`--------------------------------*/

%code requires
{
# include <ast/fwd.hh>
// Provide the declarations of the following classes for the
// %destructor clauses below to work properly.
# include <ast/exp.hh>
# include <ast/var.hh>
# include <ast/ty.hh>
# include <ast/name-ty.hh>
# include <ast/field.hh>
# include <ast/field-init.hh>
# include <ast/function-dec.hh>
# include <ast/type-dec.hh>
# include <ast/var-dec.hh>
# include <ast/chunk.hh>
# include <ast/chunk-list.hh>
}

  // FIXME: Some code was deleted here (Printers and destructors).

/*-----------------------------------------.
| Code output in the implementation file.  |
`-----------------------------------------*/

%code
{
# include <parse/tweast.hh>
# include <misc/separator.hh>
# include <misc/symbol.hh>
# include <ast/all.hh>
# include <ast/libast.hh>
# include <parse/tiger-factory.hh>

  namespace
  {

    /// Get the metavar from the specified map.
    template <typename T>
    T*
    metavar(parse::TigerDriver& td, unsigned key)
    {
      parse::Tweast* input = td.input_;
      return input->template take<T>(key);
    }

  }
}

%code
{
  #include <parse/scantiger.hh>  // header file generated with reflex --header-file
  #undef yylex
  #define yylex lexer.lex  // Within bison's parse() we should invoke lexer.lex(), not the global lex()
}

// Definition of the tokens, and their pretty-printing.
%token AND          "&"
       ARRAY        "array"
       ASSIGN       ":="
       BREAK        "break"
       CAST         "_cast"
       CLASS        "class"
       COLON        ":"
       COMMA        ","
       DIVIDE       "/"
       DO           "do"
       DOT          "."
       ELSE         "else"
       END          "end"
       EQ           "="
       EXTENDS      "extends"
       FOR          "for"
       FUNCTION     "function"
       GE           ">="
       GT           ">"
       IF           "if"
       IMPORT       "import"
       IN           "in"
       LBRACE       "{"
       LBRACK       "["
       LE           "<="
       LET          "let"
       LPAREN       "("
       LT           "<"
       MINUS        "-"
       METHOD       "method"
       NE           "<>"
       NEW          "new"
       NIL          "nil"
       OF           "of"
       OR           "|"
       PLUS         "+"
       PRIMITIVE    "primitive"
       RBRACE       "}"
       RBRACK       "]"
       RPAREN       ")"
       SEMI         ";"
       THEN         "then"
       TIMES        "*"
       TO           "to"
       TYPE         "type"
       VAR          "var"
       WHILE        "while"
       EOF 0        "end of file"


// FIXED: Some code was deleted here (More %types).
%type <ast::Exp*>             exp
%type <ast::ChunkList*>       chunks classfields
%type <ast::ChunkInterface*>  classfield
%type <ast::FunctionDec*>     fundec
%type <ast::FunctionChunk*>   funchunk
%type <ast::VarChunk*>        varchunk tyfields_var tyfields_var.1
%type <ast::MethodChunk*>     methchunk
%type <ast::MethodDec*>       methdec
%type <ast::TypeChunk*>       tychunk
%type <ast::TypeDec*>         tydec
%type <ast::NameTy*>          typeid type_id type_id_class
%type <ast::Ty*>              ty
%type <ast::Var*>             lvalue lvalue.big
%type <ast::exps_type*>       arg_list arg exps_
%type <ast::fieldinits_type*> record record_opt
%type <ast::VarDec*>          vardec tyfield_var
%type <ast::Field*>           tyfield
%type <ast::fields_type*>     tyfields  tyfields.1
%type <ast::SeqExp*>          exps

// Solving conflicts on:
// let type foo = bar
//     type baz = bat
// which can be understood as a list of two TypeChunk containing
// a unique TypeDec each, or a single TypeChunk containing two TypeDec.
// We want the latter.

// FIXED
%precedence CHUNKS
%precedence VAR
%precedence PRIMITIVE
%precedence FUNCTION
%precedence CLASS
%precedence METHOD
%precedence TYPE
%precedence THEN
%precedence ELSE

// FIXED (Priorities/associativities).
%left OR
%left AND
%nonassoc LT LE EQ NE GE GT
%left WHILE
%left DO
%left ARRAY
%left OF
%left ASSIGN
%left PLUS MINUS
%left TIMES DIVIDE
%nonassoc UMINUS


%start program

%%
program:
  /* Parsing a source program.  */
  exp { td.ast_ = $1; }
| /* Parsing an imported file.  */
  chunks { td.ast_ = $1; }
;

exps:
  %empty { $$ = make_SeqExp(@$, make_exps_type()); }
| exps_ { $$ = make_SeqExp(@$, $1);}
;

exps_:
  exp   { $$ = make_exps_type($1); }
| exps_ SEMI exp { $$ = $1; $$->emplace_back($3);}
;

%token EXP "_exp";
exp:
  // Literals
    NIL { $$ = make_NilExp(@$); }
  | INT { $$ = make_IntExp(@$, $1); }
  | STRING { $$ = make_StringExp(@$, $1); }
  // Array and record creations
  | ID LBRACK exp RBRACK OF exp { $$ = make_ArrayExp(@$ , make_NameTy(@$, $1), $3, $6);}
  | ID LBRACE record_opt RBRACE { $$ = make_RecordExp(@$ , make_NameTy(@$, $1), $3);}

  // Variables, fiels, elements of an array
  | lvalue { $$ = $1; }

  // Object creation
  | NEW typeid { $$ = make_ObjectExp(@$, $2); }

  // Method call
  | lvalue DOT ID LPAREN arg_list RPAREN {$$ = make_MethodCallExp(@$, $3, $5, $1);}

  // Function call
  | ID LPAREN arg_list RPAREN { $$ = make_CallExp (@$, $1, $3);}

  // Operations
  | MINUS exp %prec UMINUS { $$ = make_OpExp(@$, make_IntExp(@$, 0), ast::OpExp::Oper::sub, $2); }
  | exp PLUS exp { $$ = make_OpExp(@$, $1, ast::OpExp::Oper::add, $3) ; }
  | exp MINUS exp { $$ = make_OpExp(@$, $1, ast::OpExp::Oper::sub, $3) ; }
  | exp DIVIDE exp { $$ = make_OpExp(@$, $1, ast::OpExp::Oper::div, $3) ; }
  | exp TIMES exp { $$ = make_OpExp(@$, $1, ast::OpExp::Oper::mul, $3) ; }
  | exp EQ exp { $$ = make_OpExp(@$, $1, ast::OpExp::Oper::eq, $3) ; }
  | exp NE exp { $$ = make_OpExp(@$, $1, ast::OpExp::Oper::ne, $3) ; }
  | exp GT exp { $$ = make_OpExp(@$, $1, ast::OpExp::Oper::gt, $3) ; }
  | exp LT exp { $$ = make_OpExp(@$, $1, ast::OpExp::Oper::lt, $3) ; }
  | exp GE exp { $$ = make_OpExp(@$, $1, ast::OpExp::Oper::ge, $3) ; }
  | exp LE exp { $$ = make_OpExp(@$, $1, ast::OpExp::Oper::le, $3) ; }
  | exp AND exp { $$ = parse::parse(parse::Tweast() << "if " << $1 <<
    " then " << $3 << "<> 0 else 0");}
  | exp OR exp { $$ = parse::parse(parse::Tweast() << "if " << $1 <<
    " then 1" << " else " << $3);}
  | LPAREN exps RPAREN { $$ = $2; }

  // Assignments
  | lvalue ASSIGN exp { $$ = make_AssignExp(@$, $1, $3);}

  // Control structures
  | IF exp THEN exp { $$ = make_IfExp(@$, $2, $4);}
  | IF exp THEN exp ELSE exp %prec ELSE { $$ = make_IfExp(@$, $2, $4, $6);}
  | WHILE exp DO exp { $$ = make_WhileExp(@$, $2, $4);}
  | FOR ID ASSIGN exp TO exp DO exp { $$ = make_ForExp(@$, make_VarDec(@$, $2, 
  nullptr, $4), $6, $8);}
  | BREAK { $$ = make_BreakExp(@$);}
  | LET chunks IN exps END { $$ = make_LetExp(@$, $2, $4);}

  | EXP LPAREN INT RPAREN           { $$ = metavar<ast::Exp>(td, $3); }
  | CAST LPAREN exp COMMA ty RPAREN { $$ = make_CastExp(@$, $3, $5);  }


  // FIXED
;
/*---------------.
| Declarations.  |
`---------------*/

record_opt:
    %empty { $$ = make_fieldinits_type(); }
  | record { $$ = $1; }
;

record:
    ID EQ exp { $$ = make_fieldinits_type(make_FieldInit(@$, $1, $3)); }
  | ID EQ exp COMMA record  { $$ = $5; $$->emplace_back(make_FieldInit(@$, $1, $3)); }
;

arg_list:
  /* arg_list an optional list of exp */
    %empty { $$ = make_exps_type(); }
  | arg { $$ = $1; }
;

arg:
  /* list of exp separated by commas */
    exp  { $$ = make_exps_type(); $$->push_back($1); }
  | arg COMMA exp  { $$ = $1; $$->emplace_back($3);}
;

%token LVALUE "_lvalue";
lvalue:
    ID { $$ = make_SimpleVar(@$, $1);}
  | lvalue.big { $$ = $1; }
  | LVALUE LPAREN INT RPAREN    { $$ = metavar<ast::Var>(td, $3); }
;

lvalue.big:
  ID LBRACK exp RBRACK { $$ = make_SubscriptVar(@$, make_SimpleVar(@$, $1), $3); }
| lvalue DOT ID         { $$ = make_FieldVar(@$, $1, $3); }
| lvalue.big LBRACK exp RBRACK { $$ = make_SubscriptVar(@$, $1, $3); }
;


  

/*---------------.
| Declarations.  |
`---------------*/

%token CHUNKS "_chunks";
chunks:
  /* Chunks are contiguous series of declarations of the same type
     (TypeDec, FunctionDec...) to which we allow certain specfic behavior like
     self referencing.
     They are held by a ChunkList, that can be empty, like in this case:
        let
        in
            ..
        end
     which is why we end the recursion with a %empty. */
  %empty                 { $$ = make_ChunkList(@$); }
| tychunk   chunks       { $$ = $2; $$->push_front($1); }
  // FIXED
| funchunk chunks       { $$ = $2; $$->push_front($1); }
| varchunk chunks             { $$ = $2; $$->push_front($1);}
// import files
| IMPORT STRING chunks { $$ = $3; auto st = td.parse_import($2, @$); if (st != nullptr) {$$->splice_front(*td.parse_import($2, @$));}}
| CHUNKS LPAREN INT RPAREN chunks { $$ = $5; $$->splice_front(*metavar<ast::ChunkList>(td,$3));}
;

/*--------------------.
| Type Declarations.  |
`--------------------*/
varchunk:
  vardec %prec CHUNKS  { $$ = make_VarChunk(@$); $$->push_front(*$1); }
| vardec varchunk { $$ = $2; $$->push_front(*$1); }
;

vardec:
  VAR ID type_id ASSIGN exp { $$ = make_VarDec(@$, $2, $3, $5); }
;

tychunk:
  /* Use `%prec CHUNKS' to do context-dependent precedence and resolve a
     shift-reduce conflict. */
  tydec %prec CHUNKS  { $$ = make_TypeChunk(@1); $$->push_front(*$1); }
| tydec tychunk       { $$ = $2; $$->push_front(*$1); }
;

tydec:
  "type" ID "=" ty { $$ = make_TypeDec(@$, $2, $4); }
| CLASS ID type_id_class LBRACE classfields RBRACE %prec CLASS { $$ = make_TypeDec(@$, $2, 
make_ClassTy(@$, $3, $5)); }
;

funchunk:
  fundec %prec CHUNKS { $$ = make_FunctionChunk(@$); $$->push_front(*$1); }
| fundec funchunk   { $$ = $2; $$->push_front(*$1); }
;

fundec:
 FUNCTION ID LPAREN tyfields_var RPAREN  type_id EQ exp { $$ = make_FunctionDec(@$,$2,
 $4,$6,$8); }
| PRIMITIVE ID LPAREN tyfields_var RPAREN  type_id { $$ = make_FunctionDec(@$,$2,$4,$6,nullptr); }

ty:
  typeid                   { $$ = $1; }
| LBRACE tyfields RBRACE     { $$ = make_RecordTy(@$, $2); }
| ARRAY OF typeid          { $$ = make_ArrayTy(@$, $3); }
| CLASS type_id_class LBRACE classfields RBRACE   { $$ = make_ClassTy(@$, $2, $4); }
;

tyfields_var:
  %empty               { $$ = make_VarChunk(@$); }
| tyfields_var.1           { $$ = $1; }
;

tyfields_var.1:
 tyfield_var                { $$ = make_VarChunk(@$); $$->emplace_back(*$1); }
|  tyfields_var.1 "," tyfield_var { $$ = $1; $$->emplace_back(*$3); }
;

tyfield_var:
  ID ":" typeid     { $$ = make_VarDec(@$, $1, $3, nullptr); }
;

tyfields:
  %empty               { $$ = make_fields_type(); }
| tyfields.1           { $$ = $1; }
;

tyfields.1:
 tyfield                { $$ = make_fields_type($1); }
|  tyfields.1 "," tyfield { $$ = $1; $$->emplace_back($3); }
;

tyfield:
  ID ":" typeid     { $$ = make_Field(@$, $1, $3); }
;

%token NAMETY "_namety";
typeid:
  ID                    { $$ = make_NameTy(@$, $1); }
  /* This is a metavariable. It it used internally by TWEASTs to retrieve
     already parsed nodes when given an input to parse. */
| NAMETY "(" INT ")"    { $$ = metavar<ast::NameTy>(td, $3); }
;

type_id:
  %empty    { $$ = nullptr; }
| COLON typeid      { $$ = $2; }
;

type_id_class:
  %empty    { $$ = make_NameTy(@$, "Object"); }
| EXTENDS typeid    { $$ = $2; }
;

classfields:
  %empty                    { $$ = make_ChunkList(@$); }
| classfield classfields    { $$ = $2; $$->push_front($1); }
;

classfield:
  // Attribute declaration (varchunk)
  //vardec
  varchunk  { $$ = $1; }
  // Method declaration (methchunk)
| methchunk  { $$ = $1; }
;

methchunk:
  methdec %prec CHUNKS  { $$ = make_MethodChunk(@$); $$->push_front(*$1); }
| methdec methchunk      { $$ = $2; $$->push_front(*$1); }
;

methdec:
  METHOD ID LPAREN tyfields_var RPAREN type_id EQ exp   { $$ = make_MethodDec(@$, $2, $4, $6, $8); }
;

%%

void
parse::parser::error(const location_type& l, const std::string& m)
{
  // FIXED
   td.error_ << misc::error::error_type::parse
                << l << "\n" << m
                << misc::escape(m) << "\n" << &misc::error::exit;

}
