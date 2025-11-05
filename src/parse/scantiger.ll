                                                            /* -*- C++ -*- */
// %option defines the parameters with which the reflex will be launched
%option noyywrap
// To enable compatibility with bison
%option bison-complete
%option bison-cc-parser=parser
%option bison_cc_namespace=parse
%option bison-locations

%option lex=lex
// Add a param of function lex() generate in Lexer class
%option params="::parse::TigerDriver& td"
%option namespace=parse
// Name of the class generate by reflex
%option lexer=Lexer

%top{

#define YY_EXTERN_C extern "C" // For linkage rule

#include <cerrno>
#include <climits>
#include <regex>
#include <string>
#include <cmath>

#include <boost/lexical_cast.hpp>

#include <misc/contract.hh>
  // Using misc::escape is very useful to quote non printable characters.
  // For instance
  //
  //    std::cerr << misc::escape('\n') << '\n';
  //
  // reports about `\n' instead of an actual new-line character.
#include <misc/escape.hh>
#include <misc/symbol.hh>
#include <parse/parsetiger.hh>
#include <parse/tiger-driver.hh>

// FIXED (Define YY_USER_ACTION to update locations).
#define YY_USER_ACTION   td.location_.columns(yyleng);


#define TOKEN(Type)                             \
  parser::make_ ## Type(td.location_)

#define TOKEN_VAL(Type, Value)                  \
  parser::make_ ## Type(Value, td.location_)

# define CHECK_EXTENSION()                              \
  do {                                                  \
    if (!td.enable_extensions_p_)                       \
      td.error_ << misc::error::error_type::scan        \
                << td.location_                         \
                << ": invalid identifier: `"            \
                << misc::escape(text()) << "'\n";       \
  } while (false)
%}

%x SC_COMMENT SC_STRING

/* Abbreviations.  */
int             [0-9]+

/* KEYWORD */
if              "if"
array           "array"
then            "then"
while           "while"
for             "for"
else            "else"
to              "to"
do              "do"
let             "let"
in              "in"
end             "end"
of              "of"
break           "break"
nil             "nil"
function        "function"
var             "var"
type            "type"
import          "import"
primitive       "primitive"

/* Object-related keywords */

class            "class"
extends          "extends"
method           "method"
new              "new"

/* SYMBOLS */
virguile         ","
deuxpoints       ":"
pointV           ";"
lparen           "("
rparen           ")"
lcroch           "["
rcroch           "]"
lbrack           "{"
rbrack           "}"
point            "."
plus             "+"
moins            "-"
etoile           "*"
divise           "/"
egal             "="
different        "<>"
lcroco           "<"
infegal          "<="
rcroco           ">"
suppegal         ">="
and              "&"
or               "|"
assign           ":="
blank           [ \t]
id              [a-zA-Z][a-zA-Z0-9_]*|_main

%class{
  std::string stock = "";
  int cmt = 0;
  // FIXED: Some code was deleted here (Local variables).
}

%%
/* The rules.  */
{int}         {
                long long int val = atoll(text());
                if (val < -pow(2, 31) || val > pow(2, 31) - 1)
                {
                    td.error_ << misc::error::error_type::scan        
                    << td.location_                         
                    << ": invalid identifier: `"            
                    << misc::escape(text()) << "'\n";
                }
  // FIXED: Some code was deleted here (Decode, and check the value).
                return TOKEN_VAL(INT, val);
              }

{if}          {return TOKEN(IF);}
{array}       {return TOKEN(ARRAY);}
{then}        {return TOKEN(THEN);}
{while}       {return TOKEN(WHILE);}
{for}         {return TOKEN(FOR);}
{else}        {return TOKEN(ELSE);}
{to}          {return TOKEN(TO);}
{do}          {return TOKEN(DO);}
{let}         {return TOKEN(LET);}
{in}          {return TOKEN(IN);}
{end}         {return TOKEN(END);}
{of}          {return TOKEN(OF);}
{break}       {return TOKEN(BREAK);}
{nil}         {return TOKEN(NIL);}
{function}    {return TOKEN(FUNCTION);}
{var}         {return TOKEN(VAR);}
{type}        {return TOKEN(TYPE);}
{import}      {return TOKEN(IMPORT);}
{primitive}   {return TOKEN(PRIMITIVE);}

{class}       { if (td.enable_object_extensions_p_)
                    return TOKEN(CLASS);
                else
                {
                    td.error_ << misc::error::error_type::scan        
                    << td.location_                         
                    << ": invalid identifier: `"            
                    << misc::escape(text()) << "'\n"; }
                 ;}

{extends}     { if (td.enable_object_extensions_p_)
                    return TOKEN(EXTENDS);
                else
                {
                    td.error_ << misc::error::error_type::scan        
                    << td.location_                         
                    << ": invalid identifier: `"            
                    << misc::escape(text()) << "'\n"; }
                 ;}

{method}      { if (td.enable_object_extensions_p_)
                    return TOKEN(METHOD);
                else
                {
                    td.error_ << misc::error::error_type::scan        
                    << td.location_                         
                    << ": invalid identifier: `"            
                    << misc::escape(text()) << "'\n"; }
                 ;}

{new}         { if (td.enable_object_extensions_p_)
                    return TOKEN(NEW);
                else
                {
                    td.error_ << misc::error::error_type::scan        
                    << td.location_                         
                    << ": invalid identifier: `"            
                    << misc::escape(text()) << "'\n"; }
                 ;}

{different}   {return TOKEN(NE);}
{infegal}     {return TOKEN(LE);}
{suppegal}    {return TOKEN(GE);}
{assign}      {return TOKEN(ASSIGN);}
{virguile}    {return TOKEN(COMMA);}
{deuxpoints}  {return TOKEN(COLON);}
{pointV}      {return TOKEN(SEMI);}
{lparen}      {return TOKEN(LPAREN);}
{rparen}      {return TOKEN(RPAREN);}
{lcroch}      {return TOKEN(LBRACK);}
{rcroch}      {return TOKEN(RBRACK);}
{lbrack}      {return TOKEN(LBRACE);}
{rbrack}      {return TOKEN(RBRACE);}

{point}       {return TOKEN(DOT);}
{plus}        {return TOKEN(PLUS);}
{moins}       {return TOKEN(MINUS);}
{etoile}      {return TOKEN(TIMES);}
{divise}      {return TOKEN(DIVIDE);}
{egal}        {return TOKEN(EQ);}
{lcroco}      {return TOKEN(LT);}
{rcroco}      {return TOKEN(GT);}
{and}         {return TOKEN(AND);}
{or}          {return TOKEN(OR);}
\n            { td.location_.lines(yyleng) ;td.location_.step();}
{blank}       { td.location_.step();}
"/*"          { cmt += 1; start(SC_COMMENT);}
"\""          { start(SC_STRING);}
{id}          {return  TOKEN_VAL(ID,misc::symbol(text()));}
"_chunks"     {return TOKEN(CHUNKS);}
"_exp"        {return TOKEN(EXP);}
"_lvalue"     {return TOKEN(LVALUE);}
"_namety"     {return TOKEN(NAMETY);}
"_cast"       {return TOKEN(CAST);}
.             { td.error_ << misc::error::error_type::scan        
                    << td.location_                         
                    << ": invalid identifier: `"            
                    << misc::escape(text()) << "'\n"; 
                  }

<SC_COMMENT>{
"*/"          { cmt -= 1; if (cmt == 0) { start(INITIAL);}}
"/*"          { cmt += 1;}
<<EOF>>       {
               td.error_ << misc::error::error_type::scan        
                  << td.location_                         
                  << ": invalid identifier: `"            
                  << misc::escape(text()) << "'\n"; 
                  start(INITIAL);}

[ \n\r] ;
.       ;
}

<SC_STRING>{
"\""           { start(INITIAL); auto res = TOKEN_VAL(STRING, stock); stock=""; return res;}
"\a"           { stock += "\\a";}
"\b"           { stock += "\\b";}
"\f"           { stock += "\\f";}
"\n"           { stock += "\\n";}
"\r"           { stock += "\\r";}
"\t"           { stock += "\\t";}
"\v"           { stock += "\\v";}

\\[0-3][0-7][0-7] { stock += strtol(text()+1, 0, 8);}
\\x[0-9A-E]{2}    { stock += strtol(text()+2, 0, 16);}

\\\\           { stock += "\\";}

\\\"           { stock += "\""; }

\\.             {
                td.error_ << misc::error::error_type::scan
                  << td.location_
                  << ": invalid identifier: `"
                  << misc::escape(text()) << "'\n";
                  start(INITIAL);}
<<EOF>>        {
                td.error_ << misc::error::error_type::scan        
                  << td.location_                         
                  << ": invalid identifier: `"            
                  << misc::escape(text()) << "'\n";
                  start(INITIAL);}
.              { stock += text();}
}
  
  /* CA FIX, CA FIX: Some code was deleted here. */
%%
