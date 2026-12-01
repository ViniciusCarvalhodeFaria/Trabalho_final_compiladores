/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "parser.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "codigo.h"
#include "tabela.h"
#include "semantico.h"

No *raiz = NULL;
int yylex(void);
void yyerror(const char *s);
extern FILE *yyin;
extern char *yytext;

#line 87 "parser.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_T_NUM = 3,                      /* "numero"  */
  YYSYMBOL_T_ID = 4,                       /* "identificador"  */
  YYSYMBOL_T_INT = 5,                      /* "int"  */
  YYSYMBOL_T_VOID = 6,                     /* "void"  */
  YYSYMBOL_T_IF = 7,                       /* "if"  */
  YYSYMBOL_T_ELSE = 8,                     /* "else"  */
  YYSYMBOL_T_WHILE = 9,                    /* "while"  */
  YYSYMBOL_T_RETURN = 10,                  /* "return"  */
  YYSYMBOL_T_MAIS = 11,                    /* "+"  */
  YYSYMBOL_T_MENOS = 12,                   /* "-"  */
  YYSYMBOL_T_MULT = 13,                    /* "*"  */
  YYSYMBOL_T_DIV = 14,                     /* "/"  */
  YYSYMBOL_T_MENOR = 15,                   /* "<"  */
  YYSYMBOL_T_MENOR_IGUAL = 16,             /* "<="  */
  YYSYMBOL_T_MAIOR = 17,                   /* ">"  */
  YYSYMBOL_T_MAIOR_IGUAL = 18,             /* ">="  */
  YYSYMBOL_T_IGUAL = 19,                   /* "=="  */
  YYSYMBOL_T_DIFERENTE = 20,               /* "!="  */
  YYSYMBOL_T_ATRIB = 21,                   /* "="  */
  YYSYMBOL_T_PV = 22,                      /* ";"  */
  YYSYMBOL_T_VIRGULA = 23,                 /* ","  */
  YYSYMBOL_T_ABRE_PAR = 24,                /* "("  */
  YYSYMBOL_T_FECHA_PAR = 25,               /* ")"  */
  YYSYMBOL_T_ABRE_COL = 26,                /* "["  */
  YYSYMBOL_T_FECHA_COL = 27,               /* "]"  */
  YYSYMBOL_T_ABRE_CHAVE = 28,              /* "{"  */
  YYSYMBOL_T_FECHA_CHAVE = 29,             /* "}"  */
  YYSYMBOL_SEM_ELSE = 30,                  /* SEM_ELSE  */
  YYSYMBOL_YYACCEPT = 31,                  /* $accept  */
  YYSYMBOL_programa = 32,                  /* programa  */
  YYSYMBOL_lista_declaracao = 33,          /* lista_declaracao  */
  YYSYMBOL_declaracao = 34,                /* declaracao  */
  YYSYMBOL_declaracao_var = 35,            /* declaracao_var  */
  YYSYMBOL_tipo = 36,                      /* tipo  */
  YYSYMBOL_declaracao_fun = 37,            /* declaracao_fun  */
  YYSYMBOL_parametros = 38,                /* parametros  */
  YYSYMBOL_lista_parametros = 39,          /* lista_parametros  */
  YYSYMBOL_parametro = 40,                 /* parametro  */
  YYSYMBOL_bloco = 41,                     /* bloco  */
  YYSYMBOL_declaracoes_locais = 42,        /* declaracoes_locais  */
  YYSYMBOL_lista_comandos = 43,            /* lista_comandos  */
  YYSYMBOL_comando = 44,                   /* comando  */
  YYSYMBOL_comando_expressao = 45,         /* comando_expressao  */
  YYSYMBOL_comando_if = 46,                /* comando_if  */
  YYSYMBOL_comando_while = 47,             /* comando_while  */
  YYSYMBOL_comando_return = 48,            /* comando_return  */
  YYSYMBOL_expressao = 49,                 /* expressao  */
  YYSYMBOL_var = 50,                       /* var  */
  YYSYMBOL_expressao_simples = 51,         /* expressao_simples  */
  YYSYMBOL_comparacao = 52,                /* comparacao  */
  YYSYMBOL_soma_expressao = 53,            /* soma_expressao  */
  YYSYMBOL_operador_sub_add = 54,          /* operador_sub_add  */
  YYSYMBOL_termo = 55,                     /* termo  */
  YYSYMBOL_operador_mul_div = 56,          /* operador_mul_div  */
  YYSYMBOL_fator = 57,                     /* fator  */
  YYSYMBOL_chamada = 58,                   /* chamada  */
  YYSYMBOL_argumentos = 59,                /* argumentos  */
  YYSYMBOL_lista_argumentos = 60           /* lista_argumentos  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  11
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   112

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  31
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  30
/* YYNRULES -- Number of rules.  */
#define YYNRULES  66
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  108

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   285


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_uint8 yyrline[] =
{
       0,    54,    54,    57,    58,    61,    62,    63,    66,    70,
      75,    77,    77,    80,    86,    86,    88,    89,    91,    95,
     101,   106,   107,   109,   110,   113,   114,   115,   116,   117,
     119,   120,   121,   123,   127,   132,   137,   138,   143,   147,
     149,   150,   155,   156,   158,   158,   159,   159,   160,   160,
     162,   163,   164,   164,   166,   167,   168,   168,   170,   171,
     172,   173,   175,   179,   179,   181,   182
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "\"numero\"",
  "\"identificador\"", "\"int\"", "\"void\"", "\"if\"", "\"else\"",
  "\"while\"", "\"return\"", "\"+\"", "\"-\"", "\"*\"", "\"/\"", "\"<\"",
  "\"<=\"", "\">\"", "\">=\"", "\"==\"", "\"!=\"", "\"=\"", "\";\"",
  "\",\"", "\"(\"", "\")\"", "\"[\"", "\"]\"", "\"{\"", "\"}\"",
  "SEM_ELSE", "$accept", "programa", "lista_declaracao", "declaracao",
  "declaracao_var", "tipo", "declaracao_fun", "parametros",
  "lista_parametros", "parametro", "bloco", "declaracoes_locais",
  "lista_comandos", "comando", "comando_expressao", "comando_if",
  "comando_while", "comando_return", "expressao", "var",
  "expressao_simples", "comparacao", "soma_expressao", "operador_sub_add",
  "termo", "operador_mul_div", "fator", "chamada", "argumentos",
  "lista_argumentos", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-70)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-16)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
      44,   -17,   -70,   -70,     8,    68,   -70,   -70,    21,   -70,
     -70,   -70,   -70,    22,    18,   -70,    50,    58,   -70,    54,
      67,    57,    60,   -70,    59,    61,    56,    70,    63,    62,
     -70,   -70,   -70,   -70,   -70,    70,   -70,    84,     0,     5,
      71,   -70,    46,    66,    72,    13,   -70,    10,   -70,   -70,
     -70,   -70,   -70,   -70,   -70,    73,    76,   -70,    47,    64,
     -70,   -70,   -70,    10,    10,    10,    10,   -70,    77,    75,
     -70,    10,   -70,   -70,   -70,   -70,   -70,   -70,   -70,   -70,
      10,    10,   -70,   -70,    10,   -70,    78,    79,    65,    80,
      81,   -70,   -70,   -70,   -70,    69,    64,   -70,   -70,    10,
     -70,    29,    29,   -70,    83,   -70,    29,   -70
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,    11,    12,     0,     0,     4,     5,     0,     6,
       7,     1,     3,     0,     0,     8,     0,     0,    10,    12,
       0,     0,    14,    17,     0,    18,     0,     0,     0,     0,
      22,    13,    16,     9,    19,    24,    21,     0,     0,     0,
       0,    58,    40,     0,     0,     0,    31,     0,    20,    26,
      23,    25,    27,    28,    29,     0,    59,    39,    43,    51,
      55,    60,    32,    64,     0,     0,     0,    36,     0,     0,
      30,     0,    52,    53,    45,    46,    44,    47,    48,    49,
       0,     0,    56,    57,     0,    66,     0,    63,     0,     0,
       0,    37,    61,    38,    59,    42,    50,    54,    62,     0,
      41,     0,     0,    65,    33,    35,     0,    34
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -70,   -70,   -70,    89,    74,    25,   -70,   -70,   -70,    85,
      82,   -70,   -70,   -59,   -70,   -70,   -70,   -70,   -45,   -69,
     -70,   -70,    24,   -70,    17,   -70,    23,   -70,   -70,   -70
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     4,     5,     6,     7,     8,     9,    21,    22,    23,
      49,    35,    38,    50,    51,    52,    53,    54,    55,    56,
      57,    80,    58,    81,    59,    84,    60,    61,    86,    87
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      68,    40,    69,    41,    42,    10,    14,    43,    11,    44,
      45,    94,    94,    41,    42,    94,    41,    42,    85,    88,
      89,    90,    46,    14,    47,    13,    93,    15,    30,    48,
      40,    17,    41,    42,    47,    67,    43,    47,    44,    45,
      18,    20,   104,   105,    15,     1,    16,   107,    17,     2,
       3,    46,    20,    47,   103,     2,    19,    30,    72,    73,
      37,    24,    74,    75,    76,    77,    78,    79,    -2,     1,
      63,    25,    64,     2,     3,     2,     3,    82,    83,   -15,
      72,    73,    26,    27,    30,    33,    28,    29,    39,    34,
      65,   106,   100,    62,    12,    70,    66,    71,    96,    91,
      92,     0,    99,    98,    95,   101,   102,    97,    31,    36,
       0,     0,    32
};

static const yytype_int8 yycheck[] =
{
      45,     1,    47,     3,     4,    22,     1,     7,     0,     9,
      10,    80,    81,     3,     4,    84,     3,     4,    63,    64,
      65,    66,    22,     1,    24,     4,    71,    22,    28,    29,
       1,    26,     3,     4,    24,    22,     7,    24,     9,    10,
      22,    16,   101,   102,    22,     1,    24,   106,    26,     5,
       6,    22,    27,    24,    99,     5,     6,    28,    11,    12,
      35,     3,    15,    16,    17,    18,    19,    20,     0,     1,
      24,     4,    26,     5,     6,     5,     6,    13,    14,    25,
      11,    12,    25,    23,    28,    22,    27,    26,     4,    27,
      24,     8,    27,    22,     5,    22,    24,    21,    81,    22,
      25,    -1,    23,    25,    80,    25,    25,    84,    26,    35,
      -1,    -1,    27
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     1,     5,     6,    32,    33,    34,    35,    36,    37,
      22,     0,    34,     4,     1,    22,    24,    26,    22,     6,
      36,    38,    39,    40,     3,     4,    25,    23,    27,    26,
      28,    41,    40,    22,    27,    42,    35,    36,    43,     4,
       1,     3,     4,     7,     9,    10,    22,    24,    29,    41,
      44,    45,    46,    47,    48,    49,    50,    51,    53,    55,
      57,    58,    22,    24,    26,    24,    24,    22,    49,    49,
      22,    21,    11,    12,    15,    16,    17,    18,    19,    20,
      52,    54,    13,    14,    56,    49,    59,    60,    49,    49,
      49,    22,    25,    49,    50,    53,    55,    57,    25,    23,
      27,    25,    25,    49,    44,    44,     8,    44
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    31,    32,    33,    33,    34,    34,    34,    35,    35,
      35,    36,    36,    37,    38,    38,    39,    39,    40,    40,
      41,    42,    42,    43,    43,    44,    44,    44,    44,    44,
      45,    45,    45,    46,    46,    47,    48,    48,    49,    49,
      50,    50,    51,    51,    52,    52,    52,    52,    52,    52,
      53,    53,    54,    54,    55,    55,    56,    56,    57,    57,
      57,    57,    58,    59,    59,    60,    60
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     1,     1,     1,     2,     3,     6,
       4,     1,     1,     6,     1,     1,     3,     1,     2,     4,
       4,     2,     0,     2,     0,     1,     1,     1,     1,     1,
       2,     1,     2,     5,     7,     5,     2,     3,     3,     1,
       1,     4,     3,     1,     1,     1,     1,     1,     1,     1,
       3,     1,     1,     1,     3,     1,     1,     1,     1,     1,
       1,     3,     4,     1,     0,     3,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
  YYLTYPE *yylloc;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
      char const *yyp = yystr;
      for (;;)
        switch (*++yyp)
          {
          case '\'':
          case ',':
            goto do_not_strip_quotes;

          case '\\':
            if (*++yyp != '\\')
              goto do_not_strip_quotes;
            else
              goto append;

          append:
          default:
            if (yyres)
              yyres[yyn] = *yyp;
            yyn++;
            break;

          case '"':
            if (yyres)
              yyres[yyn] = '\0';
            return yyn;
          }
    do_not_strip_quotes: ;
    }

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  switch (yykind)
    {
    case YYSYMBOL_T_ID: /* "identificador"  */
#line 47 "parser.y"
            { free(((*yyvaluep).nome)); }
#line 1307 "parser.tab.c"
        break;

    case YYSYMBOL_lista_declaracao: /* lista_declaracao  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1313 "parser.tab.c"
        break;

    case YYSYMBOL_declaracao: /* declaracao  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1319 "parser.tab.c"
        break;

    case YYSYMBOL_declaracao_var: /* declaracao_var  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1325 "parser.tab.c"
        break;

    case YYSYMBOL_declaracao_fun: /* declaracao_fun  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1331 "parser.tab.c"
        break;

    case YYSYMBOL_parametros: /* parametros  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1337 "parser.tab.c"
        break;

    case YYSYMBOL_lista_parametros: /* lista_parametros  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1343 "parser.tab.c"
        break;

    case YYSYMBOL_parametro: /* parametro  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1349 "parser.tab.c"
        break;

    case YYSYMBOL_bloco: /* bloco  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1355 "parser.tab.c"
        break;

    case YYSYMBOL_declaracoes_locais: /* declaracoes_locais  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1361 "parser.tab.c"
        break;

    case YYSYMBOL_lista_comandos: /* lista_comandos  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1367 "parser.tab.c"
        break;

    case YYSYMBOL_comando: /* comando  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1373 "parser.tab.c"
        break;

    case YYSYMBOL_comando_expressao: /* comando_expressao  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1379 "parser.tab.c"
        break;

    case YYSYMBOL_comando_if: /* comando_if  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1385 "parser.tab.c"
        break;

    case YYSYMBOL_comando_while: /* comando_while  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1391 "parser.tab.c"
        break;

    case YYSYMBOL_comando_return: /* comando_return  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1397 "parser.tab.c"
        break;

    case YYSYMBOL_expressao: /* expressao  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1403 "parser.tab.c"
        break;

    case YYSYMBOL_var: /* var  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1409 "parser.tab.c"
        break;

    case YYSYMBOL_expressao_simples: /* expressao_simples  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1415 "parser.tab.c"
        break;

    case YYSYMBOL_soma_expressao: /* soma_expressao  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1421 "parser.tab.c"
        break;

    case YYSYMBOL_termo: /* termo  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1427 "parser.tab.c"
        break;

    case YYSYMBOL_fator: /* fator  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1433 "parser.tab.c"
        break;

    case YYSYMBOL_chamada: /* chamada  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1439 "parser.tab.c"
        break;

    case YYSYMBOL_argumentos: /* argumentos  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1445 "parser.tab.c"
        break;

    case YYSYMBOL_lista_argumentos: /* lista_argumentos  */
#line 48 "parser.y"
            { liberarArvore(((*yyvaluep).no)); }
#line 1451 "parser.tab.c"
        break;

      default:
        break;
    }
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      yyerror_range[1] = yylloc;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END
  *++yylsp = yylloc;

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* programa: lista_declaracao  */
#line 54 "parser.y"
                           { raiz = (yyvsp[0].no); }
#line 1749 "parser.tab.c"
    break;

  case 3: /* lista_declaracao: lista_declaracao declaracao  */
#line 57 "parser.y"
                                  { (yyval.no) = adicionarIrmao((yyvsp[-1].no), (yyvsp[0].no)); }
#line 1755 "parser.tab.c"
    break;

  case 4: /* lista_declaracao: declaracao  */
#line 58 "parser.y"
                 { (yyval.no) = (yyvsp[0].no); }
#line 1761 "parser.tab.c"
    break;

  case 5: /* declaracao: declaracao_var  */
#line 61 "parser.y"
                     { (yyval.no) = (yyvsp[0].no); }
#line 1767 "parser.tab.c"
    break;

  case 6: /* declaracao: declaracao_fun  */
#line 62 "parser.y"
                     { (yyval.no) = (yyvsp[0].no); }
#line 1773 "parser.tab.c"
    break;

  case 7: /* declaracao: error ";"  */
#line 63 "parser.y"
                 { yyerrok; (yyval.no) = NULL; }
#line 1779 "parser.tab.c"
    break;

  case 8: /* declaracao_var: tipo "identificador" ";"  */
#line 66 "parser.y"
                     {
          (yyval.no) = novoNo(NO_DECL_VAR, (yylsp[-1]).first_line);
          (yyval.no)->tipo_dado = (yyvsp[-2].num); (yyval.no)->nome = (yyvsp[-1].nome);
      }
#line 1788 "parser.tab.c"
    break;

  case 9: /* declaracao_var: tipo "identificador" "[" "numero" "]" ";"  */
#line 70 "parser.y"
                                                  {
          (yyval.no) = novoNo(NO_DECL_VAR, (yylsp[-4]).first_line);
          (yyval.no)->tipo_dado = (yyvsp[-5].num); (yyval.no)->nome = (yyvsp[-4].nome);
          (yyval.no)->eh_vetor = 1; (yyval.no)->num = (yyvsp[-2].num);
      }
#line 1798 "parser.tab.c"
    break;

  case 10: /* declaracao_var: tipo "identificador" error ";"  */
#line 75 "parser.y"
                           { free((yyvsp[-2].nome)); yyerrok; (yyval.no) = NULL; }
#line 1804 "parser.tab.c"
    break;

  case 11: /* tipo: "int"  */
#line 77 "parser.y"
            { (yyval.num) = TIPO_INT; }
#line 1810 "parser.tab.c"
    break;

  case 12: /* tipo: "void"  */
#line 77 "parser.y"
                                        { (yyval.num) = TIPO_VOID; }
#line 1816 "parser.tab.c"
    break;

  case 13: /* declaracao_fun: tipo "identificador" "(" parametros ")" bloco  */
#line 80 "parser.y"
                                                      {
        (yyval.no) = novoNo(NO_DECL_FUN, (yylsp[-4]).first_line);
        (yyval.no)->tipo_dado = (yyvsp[-5].num); (yyval.no)->nome = (yyvsp[-4].nome);
        (yyval.no)->filho[0] = (yyvsp[-2].no); (yyval.no)->filho[1] = (yyvsp[0].no);
    }
#line 1826 "parser.tab.c"
    break;

  case 14: /* parametros: lista_parametros  */
#line 86 "parser.y"
                             { (yyval.no) = (yyvsp[0].no); }
#line 1832 "parser.tab.c"
    break;

  case 15: /* parametros: "void"  */
#line 86 "parser.y"
                                                   { (yyval.no) = NULL; }
#line 1838 "parser.tab.c"
    break;

  case 16: /* lista_parametros: lista_parametros "," parametro  */
#line 88 "parser.y"
                                           { (yyval.no) = adicionarIrmao((yyvsp[-2].no), (yyvsp[0].no)); }
#line 1844 "parser.tab.c"
    break;

  case 17: /* lista_parametros: parametro  */
#line 89 "parser.y"
                { (yyval.no) = (yyvsp[0].no); }
#line 1850 "parser.tab.c"
    break;

  case 18: /* parametro: tipo "identificador"  */
#line 91 "parser.y"
                {
          (yyval.no) = novoNo(NO_PARAM, (yylsp[0]).first_line);
          (yyval.no)->tipo_dado = (yyvsp[-1].num); (yyval.no)->nome = (yyvsp[0].nome);
      }
#line 1859 "parser.tab.c"
    break;

  case 19: /* parametro: tipo "identificador" "[" "]"  */
#line 95 "parser.y"
                                       {
          (yyval.no) = novoNo(NO_PARAM, (yylsp[-2]).first_line);
          (yyval.no)->tipo_dado = (yyvsp[-3].num); (yyval.no)->nome = (yyvsp[-2].nome); (yyval.no)->eh_vetor = 1;
      }
#line 1868 "parser.tab.c"
    break;

  case 20: /* bloco: "{" declaracoes_locais lista_comandos "}"  */
#line 101 "parser.y"
                                                                 {
        (yyval.no) = novoNo(NO_BLOCO, (yylsp[-3]).first_line);
        (yyval.no)->filho[0] = (yyvsp[-2].no); (yyval.no)->filho[1] = (yyvsp[-1].no);
    }
#line 1877 "parser.tab.c"
    break;

  case 21: /* declaracoes_locais: declaracoes_locais declaracao_var  */
#line 106 "parser.y"
                                        { (yyval.no) = adicionarIrmao((yyvsp[-1].no), (yyvsp[0].no)); }
#line 1883 "parser.tab.c"
    break;

  case 22: /* declaracoes_locais: %empty  */
#line 107 "parser.y"
             { (yyval.no) = NULL; }
#line 1889 "parser.tab.c"
    break;

  case 23: /* lista_comandos: lista_comandos comando  */
#line 109 "parser.y"
                             { (yyval.no) = adicionarIrmao((yyvsp[-1].no), (yyvsp[0].no)); }
#line 1895 "parser.tab.c"
    break;

  case 24: /* lista_comandos: %empty  */
#line 110 "parser.y"
             { (yyval.no) = NULL; }
#line 1901 "parser.tab.c"
    break;

  case 25: /* comando: comando_expressao  */
#line 113 "parser.y"
                        { (yyval.no) = (yyvsp[0].no); }
#line 1907 "parser.tab.c"
    break;

  case 26: /* comando: bloco  */
#line 114 "parser.y"
            { (yyval.no) = (yyvsp[0].no); }
#line 1913 "parser.tab.c"
    break;

  case 27: /* comando: comando_if  */
#line 115 "parser.y"
                 { (yyval.no) = (yyvsp[0].no); }
#line 1919 "parser.tab.c"
    break;

  case 28: /* comando: comando_while  */
#line 116 "parser.y"
                    { (yyval.no) = (yyvsp[0].no); }
#line 1925 "parser.tab.c"
    break;

  case 29: /* comando: comando_return  */
#line 117 "parser.y"
                     { (yyval.no) = (yyvsp[0].no); }
#line 1931 "parser.tab.c"
    break;

  case 30: /* comando_expressao: expressao ";"  */
#line 119 "parser.y"
                     { (yyval.no) = (yyvsp[-1].no); }
#line 1937 "parser.tab.c"
    break;

  case 31: /* comando_expressao: ";"  */
#line 120 "parser.y"
           { (yyval.no) = NULL; }
#line 1943 "parser.tab.c"
    break;

  case 32: /* comando_expressao: error ";"  */
#line 121 "parser.y"
                 { yyerrok; (yyval.no) = NULL; }
#line 1949 "parser.tab.c"
    break;

  case 33: /* comando_if: "if" "(" expressao ")" comando  */
#line 123 "parser.y"
                                                                   {
          (yyval.no) = novoNo(NO_IF, (yylsp[-4]).first_line);
          (yyval.no)->filho[0] = (yyvsp[-2].no); (yyval.no)->filho[1] = (yyvsp[0].no);
      }
#line 1958 "parser.tab.c"
    break;

  case 34: /* comando_if: "if" "(" expressao ")" comando "else" comando  */
#line 127 "parser.y"
                                                                   {
          (yyval.no) = novoNo(NO_IF, (yylsp[-6]).first_line);
          (yyval.no)->filho[0] = (yyvsp[-4].no); (yyval.no)->filho[1] = (yyvsp[-2].no); (yyval.no)->filho[2] = (yyvsp[0].no);
      }
#line 1967 "parser.tab.c"
    break;

  case 35: /* comando_while: "while" "(" expressao ")" comando  */
#line 132 "parser.y"
                                                     {
        (yyval.no) = novoNo(NO_WHILE, (yylsp[-4]).first_line);
        (yyval.no)->filho[0] = (yyvsp[-2].no); (yyval.no)->filho[1] = (yyvsp[0].no);
    }
#line 1976 "parser.tab.c"
    break;

  case 36: /* comando_return: "return" ";"  */
#line 137 "parser.y"
                    { (yyval.no) = novoNo(NO_RETURN, (yylsp[-1]).first_line); }
#line 1982 "parser.tab.c"
    break;

  case 37: /* comando_return: "return" expressao ";"  */
#line 138 "parser.y"
                              {
          (yyval.no) = novoNo(NO_RETURN, (yylsp[-2]).first_line); (yyval.no)->filho[0] = (yyvsp[-1].no);
      }
#line 1990 "parser.tab.c"
    break;

  case 38: /* expressao: var "=" expressao  */
#line 143 "parser.y"
                            {
          (yyval.no) = novoNo(NO_ATRIB, (yylsp[-1]).first_line);
          (yyval.no)->filho[0] = (yyvsp[-2].no); (yyval.no)->filho[1] = (yyvsp[0].no);
      }
#line 1999 "parser.tab.c"
    break;

  case 39: /* expressao: expressao_simples  */
#line 147 "parser.y"
                        { (yyval.no) = (yyvsp[0].no); }
#line 2005 "parser.tab.c"
    break;

  case 40: /* var: "identificador"  */
#line 149 "parser.y"
           { (yyval.no) = novoNo(NO_ID, (yylsp[0]).first_line); (yyval.no)->nome = (yyvsp[0].nome); }
#line 2011 "parser.tab.c"
    break;

  case 41: /* var: "identificador" "[" expressao "]"  */
#line 150 "parser.y"
                                            {
          (yyval.no) = novoNo(NO_ID, (yylsp[-3]).first_line);
          (yyval.no)->nome = (yyvsp[-3].nome); (yyval.no)->filho[0] = (yyvsp[-1].no);
      }
#line 2020 "parser.tab.c"
    break;

  case 42: /* expressao_simples: soma_expressao comparacao soma_expressao  */
#line 155 "parser.y"
                                               { (yyval.no) = novoNoOp((yyvsp[-1].num), (yyvsp[-2].no), (yyvsp[0].no), (yylsp[-1]).first_line); }
#line 2026 "parser.tab.c"
    break;

  case 43: /* expressao_simples: soma_expressao  */
#line 156 "parser.y"
                     { (yyval.no) = (yyvsp[0].no); }
#line 2032 "parser.tab.c"
    break;

  case 44: /* comparacao: ">"  */
#line 158 "parser.y"
              { (yyval.num) = T_MAIOR; }
#line 2038 "parser.tab.c"
    break;

  case 45: /* comparacao: "<"  */
#line 158 "parser.y"
                                          { (yyval.num) = T_MENOR; }
#line 2044 "parser.tab.c"
    break;

  case 46: /* comparacao: "<="  */
#line 159 "parser.y"
                    { (yyval.num) = T_MENOR_IGUAL; }
#line 2050 "parser.tab.c"
    break;

  case 47: /* comparacao: ">="  */
#line 159 "parser.y"
                                                            { (yyval.num) = T_MAIOR_IGUAL; }
#line 2056 "parser.tab.c"
    break;

  case 48: /* comparacao: "=="  */
#line 160 "parser.y"
              { (yyval.num) = T_IGUAL; }
#line 2062 "parser.tab.c"
    break;

  case 49: /* comparacao: "!="  */
#line 160 "parser.y"
                                              { (yyval.num) = T_DIFERENTE; }
#line 2068 "parser.tab.c"
    break;

  case 50: /* soma_expressao: soma_expressao operador_sub_add termo  */
#line 162 "parser.y"
                                            { (yyval.no) = novoNoOp((yyvsp[-1].num), (yyvsp[-2].no), (yyvsp[0].no), (yylsp[-1]).first_line); }
#line 2074 "parser.tab.c"
    break;

  case 51: /* soma_expressao: termo  */
#line 163 "parser.y"
            { (yyval.no) = (yyvsp[0].no); }
#line 2080 "parser.tab.c"
    break;

  case 52: /* operador_sub_add: "+"  */
#line 164 "parser.y"
                         { (yyval.num) = T_MAIS; }
#line 2086 "parser.tab.c"
    break;

  case 53: /* operador_sub_add: "-"  */
#line 164 "parser.y"
                                                    { (yyval.num) = T_MENOS; }
#line 2092 "parser.tab.c"
    break;

  case 54: /* termo: termo operador_mul_div fator  */
#line 166 "parser.y"
                                   { (yyval.no) = novoNoOp((yyvsp[-1].num), (yyvsp[-2].no), (yyvsp[0].no), (yylsp[-1]).first_line); }
#line 2098 "parser.tab.c"
    break;

  case 55: /* termo: fator  */
#line 167 "parser.y"
            { (yyval.no) = (yyvsp[0].no); }
#line 2104 "parser.tab.c"
    break;

  case 56: /* operador_mul_div: "*"  */
#line 168 "parser.y"
                         { (yyval.num) = T_MULT; }
#line 2110 "parser.tab.c"
    break;

  case 57: /* operador_mul_div: "/"  */
#line 168 "parser.y"
                                                  { (yyval.num) = T_DIV; }
#line 2116 "parser.tab.c"
    break;

  case 58: /* fator: "numero"  */
#line 170 "parser.y"
            { (yyval.no) = novoNoNum((yyvsp[0].num), (yylsp[0]).first_line); }
#line 2122 "parser.tab.c"
    break;

  case 59: /* fator: var  */
#line 171 "parser.y"
          { (yyval.no) = (yyvsp[0].no); }
#line 2128 "parser.tab.c"
    break;

  case 60: /* fator: chamada  */
#line 172 "parser.y"
              { (yyval.no) = (yyvsp[0].no); }
#line 2134 "parser.tab.c"
    break;

  case 61: /* fator: "(" expressao ")"  */
#line 173 "parser.y"
                                       { (yyval.no) = (yyvsp[-1].no); }
#line 2140 "parser.tab.c"
    break;

  case 62: /* chamada: "identificador" "(" argumentos ")"  */
#line 175 "parser.y"
                                           {
        (yyval.no) = novoNo(NO_CHAMADA, (yylsp[-3]).first_line);
        (yyval.no)->nome = (yyvsp[-3].nome); (yyval.no)->filho[0] = (yyvsp[-1].no);
    }
#line 2149 "parser.tab.c"
    break;

  case 63: /* argumentos: lista_argumentos  */
#line 179 "parser.y"
                             { (yyval.no) = (yyvsp[0].no); }
#line 2155 "parser.tab.c"
    break;

  case 64: /* argumentos: %empty  */
#line 179 "parser.y"
                                                   { (yyval.no) = NULL; }
#line 2161 "parser.tab.c"
    break;

  case 65: /* lista_argumentos: lista_argumentos "," expressao  */
#line 181 "parser.y"
                                           { (yyval.no) = adicionarIrmao((yyvsp[-2].no), (yyvsp[0].no)); }
#line 2167 "parser.tab.c"
    break;

  case 66: /* lista_argumentos: expressao  */
#line 182 "parser.y"
                { (yyval.no) = (yyvsp[0].no); }
#line 2173 "parser.tab.c"
    break;


#line 2177 "parser.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken, &yylloc};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  yyerror_range[1] = yylloc;
  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval, &yylloc);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 184 "parser.y"


int main(int argc, char **argv) {
    int resultado;
    if (argc > 2) {
        fprintf(stderr, "Uso: %s [arquivo.cm]\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (argc == 2) {
        yyin = fopen(argv[1], "r");
        if (yyin == NULL) { perror(argv[1]); return EXIT_FAILURE; }
    }
    resultado = yyparse();
    if (argc == 2) fclose(yyin);
    if (resultado != 0 || yynerrs > 0) {
        liberarArvore(raiz);
        return EXIT_FAILURE;
    }
    resultado = analisarSemantica(raiz);
    if (resultado == 0) {
        printf("===== TABELA DE SIMBOLOS =====\n");
        imprimirTabela();
        printf("\n===== ARVORE SINTATICA =====\n");
        imprimirArvore(raiz, 0);
        printf("\n===== CODIGO INTERMEDIARIO =====\n");
        gerarCodigo(raiz);
    }
    liberarTabela();
    liberarArvore(raiz);
    return resultado == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

void yyerror(const char *s) {
    char msg[512], *esperado, *ou;
    strncpy(msg, s, sizeof msg - 1);
    msg[sizeof msg - 1] = '\0';
    esperado = strstr(msg, ", expecting ");
    if (esperado != NULL) {
        esperado += strlen(", expecting ");
        ou = strstr(esperado, " or ");
        if (ou != NULL) *ou = '\0';
    }
    fprintf(stderr, "ERRO SINTATICO: token inesperado ``%s'', esperado ``%s'' - LINHA: %d\n",
            yytext[0] ? yytext : "EOF",
            esperado == NULL ? "token valido" : esperado, yylloc.first_line);
}
