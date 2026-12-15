/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_GRAM_H_INCLUDED
# define YY_YY_GRAM_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    AND = 258,                     /* AND  */
    AT = 259,                      /* AT  */
    ATTACH = 260,                  /* ATTACH  */
    BLOCK = 261,                   /* BLOCK  */
    BUILD = 262,                   /* BUILD  */
    CHAR = 263,                    /* CHAR  */
    COLONEQ = 264,                 /* COLONEQ  */
    COMPILE_WITH = 265,            /* COMPILE_WITH  */
    CONFIG = 266,                  /* CONFIG  */
    DEFFS = 267,                   /* DEFFS  */
    DEFINE = 268,                  /* DEFINE  */
    DEFOPT = 269,                  /* DEFOPT  */
    DEFPARAM = 270,                /* DEFPARAM  */
    DEFFLAG = 271,                 /* DEFFLAG  */
    DEFPSEUDO = 272,               /* DEFPSEUDO  */
    DEFPSEUDODEV = 273,            /* DEFPSEUDODEV  */
    DEVICE = 274,                  /* DEVICE  */
    DEVCLASS = 275,                /* DEVCLASS  */
    DUMPS = 276,                   /* DUMPS  */
    DEVICE_MAJOR = 277,            /* DEVICE_MAJOR  */
    ENDFILE = 278,                 /* ENDFILE  */
    XFILE = 279,                   /* XFILE  */
    FILE_SYSTEM = 280,             /* FILE_SYSTEM  */
    FLAGS = 281,                   /* FLAGS  */
    IDENT = 282,                   /* IDENT  */
    IOCONF = 283,                  /* IOCONF  */
    LINKZERO = 284,                /* LINKZERO  */
    XMACHINE = 285,                /* XMACHINE  */
    MAJOR = 286,                   /* MAJOR  */
    MAKEOPTIONS = 287,             /* MAKEOPTIONS  */
    MAXUSERS = 288,                /* MAXUSERS  */
    MAXPARTITIONS = 289,           /* MAXPARTITIONS  */
    MINOR = 290,                   /* MINOR  */
    MKFLAGVAR = 291,               /* MKFLAGVAR  */
    NEEDS_COUNT = 292,             /* NEEDS_COUNT  */
    NEEDS_FLAG = 293,              /* NEEDS_FLAG  */
    NO = 294,                      /* NO  */
    CNO = 295,                     /* CNO  */
    XOBJECT = 296,                 /* XOBJECT  */
    OBSOLETE = 297,                /* OBSOLETE  */
    ON = 298,                      /* ON  */
    OPTIONS = 299,                 /* OPTIONS  */
    PACKAGE = 300,                 /* PACKAGE  */
    PLUSEQ = 301,                  /* PLUSEQ  */
    PREFIX = 302,                  /* PREFIX  */
    BUILDPREFIX = 303,             /* BUILDPREFIX  */
    PSEUDO_DEVICE = 304,           /* PSEUDO_DEVICE  */
    PSEUDO_ROOT = 305,             /* PSEUDO_ROOT  */
    ROOT = 306,                    /* ROOT  */
    SELECT = 307,                  /* SELECT  */
    SINGLE = 308,                  /* SINGLE  */
    SOURCE = 309,                  /* SOURCE  */
    TYPE = 310,                    /* TYPE  */
    VECTOR = 311,                  /* VECTOR  */
    VERSION = 312,                 /* VERSION  */
    WITH = 313,                    /* WITH  */
    NUMBER = 314,                  /* NUMBER  */
    PATHNAME = 315,                /* PATHNAME  */
    QSTRING = 316,                 /* QSTRING  */
    WORD = 317,                    /* WORD  */
    EMPTYSTRING = 318,             /* EMPTYSTRING  */
    ENDDEFS = 319                  /* ENDDEFS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define AND 258
#define AT 259
#define ATTACH 260
#define BLOCK 261
#define BUILD 262
#define CHAR 263
#define COLONEQ 264
#define COMPILE_WITH 265
#define CONFIG 266
#define DEFFS 267
#define DEFINE 268
#define DEFOPT 269
#define DEFPARAM 270
#define DEFFLAG 271
#define DEFPSEUDO 272
#define DEFPSEUDODEV 273
#define DEVICE 274
#define DEVCLASS 275
#define DUMPS 276
#define DEVICE_MAJOR 277
#define ENDFILE 278
#define XFILE 279
#define FILE_SYSTEM 280
#define FLAGS 281
#define IDENT 282
#define IOCONF 283
#define LINKZERO 284
#define XMACHINE 285
#define MAJOR 286
#define MAKEOPTIONS 287
#define MAXUSERS 288
#define MAXPARTITIONS 289
#define MINOR 290
#define MKFLAGVAR 291
#define NEEDS_COUNT 292
#define NEEDS_FLAG 293
#define NO 294
#define CNO 295
#define XOBJECT 296
#define OBSOLETE 297
#define ON 298
#define OPTIONS 299
#define PACKAGE 300
#define PLUSEQ 301
#define PREFIX 302
#define BUILDPREFIX 303
#define PSEUDO_DEVICE 304
#define PSEUDO_ROOT 305
#define ROOT 306
#define SELECT 307
#define SINGLE 308
#define SOURCE 309
#define TYPE 310
#define VECTOR 311
#define VERSION 312
#define WITH 313
#define NUMBER 314
#define PATHNAME 315
#define QSTRING 316
#define WORD 317
#define EMPTYSTRING 318
#define ENDDEFS 319

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 157 "gram.y"

	struct	attr *attr;
	struct	devbase *devb;
	struct	deva *deva;
	struct	nvlist *list;
	struct defoptlist *defoptlist;
	struct loclist *loclist;
	struct attrlist *attrlist;
	struct condexpr *condexpr;
	const char *str;
	struct	numconst num;
	int64_t	val;
	u_char	flag;
	devmajor_t devmajor;
	int32_t i32;

#line 212 "gram.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_GRAM_H_INCLUDED  */
