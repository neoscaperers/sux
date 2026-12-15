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
#line 1 "gram.y"

/*	$NetBSD: gram.y,v 1.58 2026/09/06 04:10:15 mlelstv Exp $	*/

/*
 * Copyright (c) 1992, 1993
 *	The Regents of the University of California.  All rights reserved.
 *
 * This software was developed by the Computer Systems Engineering group
 * at Lawrence Berkeley Laboratory under DARPA contract BG 91-66 and
 * contributed to Berkeley.
 *
 * All advertising materials mentioning features or use of this software
 * must display the following acknowledgement:
 *	This product includes software developed by the University of
 *	California, Lawrence Berkeley Laboratories.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 *	from: @(#)gram.y	8.1 (Berkeley) 6/6/93
 */

#include <sys/cdefs.h>
__RCSID("$NetBSD: gram.y,v 1.58 2026/09/06 04:10:15 mlelstv Exp $");

#include <sys/types.h>
#include <sys/param.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "defs.h"
#include "sem.h"

static void check_version(void);

#define	FORMAT(n) (((n).fmt == 8 && (n).val != 0) ? "0%llo" : \
    ((n).fmt == 16) ? "0x%llx" : "%lld")

#define	stop(s)	cfgerror(s), exit(1)

static	struct	config conf;	/* at most one active at a time */
static	int	nowarn;		/* if warning suppression is on */


/*
 * Allocation wrapper functions
 */
static void wrap_alloc(void *ptr, unsigned code);
static void wrap_continue(void);
static void wrap_cleanup(void);

/*
 * Allocation wrapper type codes
 */
#define WRAP_CODE_nvlist	1
#define WRAP_CODE_defoptlist	2
#define WRAP_CODE_loclist	3
#define WRAP_CODE_attrlist	4
#define WRAP_CODE_condexpr	5

/*
 * The allocation wrappers themselves
 */
#define DECL_ALLOCWRAP(t)	static struct t *wrap_mk_##t(struct t *arg)

DECL_ALLOCWRAP(nvlist);
DECL_ALLOCWRAP(defoptlist);
DECL_ALLOCWRAP(loclist);
DECL_ALLOCWRAP(attrlist);
DECL_ALLOCWRAP(condexpr);

/* allow shorter names */
#define wrap_mk_loc(p) wrap_mk_loclist(p)
#define wrap_mk_cx(p) wrap_mk_condexpr(p)

/*
 * Macros for allocating new objects
 */

/* old-style for struct nvlist */
#define	new0(n,s,p,i,x)	wrap_mk_nvlist(newnv(n, s, p, i, x))
#define	new_n(n)	new0(n, NULL, NULL, 0, NULL)
#define	new_nx(n, x)	new0(n, NULL, NULL, 0, x)
#define	new_ns(n, s)	new0(n, s, NULL, 0, NULL)
#define	new_si(s, i)	new0(NULL, s, NULL, i, NULL)
#define	new_spi(s, p, i)	new0(NULL, s, p, i, NULL)
#define	new_nsi(n,s,i)	new0(n, s, NULL, i, NULL)
#define	new_np(n, p)	new0(n, NULL, p, 0, NULL)
#define	new_s(s)	new0(NULL, s, NULL, 0, NULL)
#define	new_p(p)	new0(NULL, NULL, p, 0, NULL)
#define	new_px(p, x)	new0(NULL, NULL, p, 0, x)
#define	new_sx(s, x)	new0(NULL, s, NULL, 0, x)
#define	new_nsx(n,s,x)	new0(n, s, NULL, 0, x)
#define	new_i(i)	new0(NULL, NULL, NULL, i, NULL)

/* new style, type-polymorphic; ordinary and for types with multiple flavors */
#define MK0(t)		wrap_mk_##t(mk_##t())
#define MK1(t, a0)	wrap_mk_##t(mk_##t(a0))
#define MK2(t, a0, a1)	wrap_mk_##t(mk_##t(a0, a1))
#define MK3(t, a0, a1, a2)	wrap_mk_##t(mk_##t(a0, a1, a2))

#define MKF0(t, f)		wrap_mk_##t(mk_##t##_##f())
#define MKF1(t, f, a0)		wrap_mk_##t(mk_##t##_##f(a0))
#define MKF2(t, f, a0, a1)	wrap_mk_##t(mk_##t##_##f(a0, a1))

/*
 * Data constructors
 */

static struct defoptlist *mk_defoptlist(const char *, const char *,
					const char *);
static struct loclist *mk_loc(const char *, const char *, long long);
static struct loclist *mk_loc_val(const char *, struct loclist *);
static struct attrlist *mk_attrlist(struct attrlist *, struct attr *);
static struct condexpr *mk_cx_atom(const char *);
static struct condexpr *mk_cx_not(struct condexpr *);
static struct condexpr *mk_cx_and(struct condexpr *, struct condexpr *);
static struct condexpr *mk_cx_or(struct condexpr *, struct condexpr *);

/*
 * Other private functions
 */

static	void	setmachine(const char *, const char *, struct nvlist *, int);
static	void	check_maxpart(void);

static struct loclist *present_loclist(struct loclist *ll);
static void app(struct loclist *, struct loclist *);
static struct loclist *locarray(const char *, int, struct loclist *, int);
static struct loclist *namelocvals(const char *, struct loclist *);


#line 227 "gram.c"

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

#include "gram.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_AND = 3,                        /* AND  */
  YYSYMBOL_AT = 4,                         /* AT  */
  YYSYMBOL_ATTACH = 5,                     /* ATTACH  */
  YYSYMBOL_BLOCK = 6,                      /* BLOCK  */
  YYSYMBOL_BUILD = 7,                      /* BUILD  */
  YYSYMBOL_CHAR = 8,                       /* CHAR  */
  YYSYMBOL_COLONEQ = 9,                    /* COLONEQ  */
  YYSYMBOL_COMPILE_WITH = 10,              /* COMPILE_WITH  */
  YYSYMBOL_CONFIG = 11,                    /* CONFIG  */
  YYSYMBOL_DEFFS = 12,                     /* DEFFS  */
  YYSYMBOL_DEFINE = 13,                    /* DEFINE  */
  YYSYMBOL_DEFOPT = 14,                    /* DEFOPT  */
  YYSYMBOL_DEFPARAM = 15,                  /* DEFPARAM  */
  YYSYMBOL_DEFFLAG = 16,                   /* DEFFLAG  */
  YYSYMBOL_DEFPSEUDO = 17,                 /* DEFPSEUDO  */
  YYSYMBOL_DEFPSEUDODEV = 18,              /* DEFPSEUDODEV  */
  YYSYMBOL_DEVICE = 19,                    /* DEVICE  */
  YYSYMBOL_DEVCLASS = 20,                  /* DEVCLASS  */
  YYSYMBOL_DUMPS = 21,                     /* DUMPS  */
  YYSYMBOL_DEVICE_MAJOR = 22,              /* DEVICE_MAJOR  */
  YYSYMBOL_ENDFILE = 23,                   /* ENDFILE  */
  YYSYMBOL_XFILE = 24,                     /* XFILE  */
  YYSYMBOL_FILE_SYSTEM = 25,               /* FILE_SYSTEM  */
  YYSYMBOL_FLAGS = 26,                     /* FLAGS  */
  YYSYMBOL_IDENT = 27,                     /* IDENT  */
  YYSYMBOL_IOCONF = 28,                    /* IOCONF  */
  YYSYMBOL_LINKZERO = 29,                  /* LINKZERO  */
  YYSYMBOL_XMACHINE = 30,                  /* XMACHINE  */
  YYSYMBOL_MAJOR = 31,                     /* MAJOR  */
  YYSYMBOL_MAKEOPTIONS = 32,               /* MAKEOPTIONS  */
  YYSYMBOL_MAXUSERS = 33,                  /* MAXUSERS  */
  YYSYMBOL_MAXPARTITIONS = 34,             /* MAXPARTITIONS  */
  YYSYMBOL_MINOR = 35,                     /* MINOR  */
  YYSYMBOL_MKFLAGVAR = 36,                 /* MKFLAGVAR  */
  YYSYMBOL_NEEDS_COUNT = 37,               /* NEEDS_COUNT  */
  YYSYMBOL_NEEDS_FLAG = 38,                /* NEEDS_FLAG  */
  YYSYMBOL_NO = 39,                        /* NO  */
  YYSYMBOL_CNO = 40,                       /* CNO  */
  YYSYMBOL_XOBJECT = 41,                   /* XOBJECT  */
  YYSYMBOL_OBSOLETE = 42,                  /* OBSOLETE  */
  YYSYMBOL_ON = 43,                        /* ON  */
  YYSYMBOL_OPTIONS = 44,                   /* OPTIONS  */
  YYSYMBOL_PACKAGE = 45,                   /* PACKAGE  */
  YYSYMBOL_PLUSEQ = 46,                    /* PLUSEQ  */
  YYSYMBOL_PREFIX = 47,                    /* PREFIX  */
  YYSYMBOL_BUILDPREFIX = 48,               /* BUILDPREFIX  */
  YYSYMBOL_PSEUDO_DEVICE = 49,             /* PSEUDO_DEVICE  */
  YYSYMBOL_PSEUDO_ROOT = 50,               /* PSEUDO_ROOT  */
  YYSYMBOL_ROOT = 51,                      /* ROOT  */
  YYSYMBOL_SELECT = 52,                    /* SELECT  */
  YYSYMBOL_SINGLE = 53,                    /* SINGLE  */
  YYSYMBOL_SOURCE = 54,                    /* SOURCE  */
  YYSYMBOL_TYPE = 55,                      /* TYPE  */
  YYSYMBOL_VECTOR = 56,                    /* VECTOR  */
  YYSYMBOL_VERSION = 57,                   /* VERSION  */
  YYSYMBOL_WITH = 58,                      /* WITH  */
  YYSYMBOL_NUMBER = 59,                    /* NUMBER  */
  YYSYMBOL_PATHNAME = 60,                  /* PATHNAME  */
  YYSYMBOL_QSTRING = 61,                   /* QSTRING  */
  YYSYMBOL_WORD = 62,                      /* WORD  */
  YYSYMBOL_EMPTYSTRING = 63,               /* EMPTYSTRING  */
  YYSYMBOL_ENDDEFS = 64,                   /* ENDDEFS  */
  YYSYMBOL_65_n_ = 65,                     /* '\n'  */
  YYSYMBOL_66_ = 66,                       /* '{'  */
  YYSYMBOL_67_ = 67,                       /* '}'  */
  YYSYMBOL_68_ = 68,                       /* ','  */
  YYSYMBOL_69_ = 69,                       /* '='  */
  YYSYMBOL_70_ = 70,                       /* ':'  */
  YYSYMBOL_71_ = 71,                       /* '['  */
  YYSYMBOL_72_ = 72,                       /* ']'  */
  YYSYMBOL_73_ = 73,                       /* '?'  */
  YYSYMBOL_74_ = 74,                       /* '*'  */
  YYSYMBOL_75_ = 75,                       /* '|'  */
  YYSYMBOL_76_ = 76,                       /* '&'  */
  YYSYMBOL_77_ = 77,                       /* '!'  */
  YYSYMBOL_78_ = 78,                       /* '('  */
  YYSYMBOL_79_ = 79,                       /* ')'  */
  YYSYMBOL_80_ = 80,                       /* '-'  */
  YYSYMBOL_YYACCEPT = 81,                  /* $accept  */
  YYSYMBOL_configuration = 82,             /* configuration  */
  YYSYMBOL_topthings = 83,                 /* topthings  */
  YYSYMBOL_topthing = 84,                  /* topthing  */
  YYSYMBOL_machine_spec = 85,              /* machine_spec  */
  YYSYMBOL_subarches = 86,                 /* subarches  */
  YYSYMBOL_no = 87,                        /* no  */
  YYSYMBOL_definition_part = 88,           /* definition_part  */
  YYSYMBOL_definitions = 89,               /* definitions  */
  YYSYMBOL_definition = 90,                /* definition  */
  YYSYMBOL_define_file = 91,               /* define_file  */
  YYSYMBOL_define_object = 92,             /* define_object  */
  YYSYMBOL_define_device_major = 93,       /* define_device_major  */
  YYSYMBOL_define_prefix = 94,             /* define_prefix  */
  YYSYMBOL_define_buildprefix = 95,        /* define_buildprefix  */
  YYSYMBOL_define_devclass = 96,           /* define_devclass  */
  YYSYMBOL_define_filesystems = 97,        /* define_filesystems  */
  YYSYMBOL_define_attribute = 98,          /* define_attribute  */
  YYSYMBOL_define_option = 99,             /* define_option  */
  YYSYMBOL_define_flag = 100,              /* define_flag  */
  YYSYMBOL_define_flag_mkvar = 101,        /* define_flag_mkvar  */
  YYSYMBOL_define_obsolete_flag = 102,     /* define_obsolete_flag  */
  YYSYMBOL_define_param = 103,             /* define_param  */
  YYSYMBOL_define_obsolete_param = 104,    /* define_obsolete_param  */
  YYSYMBOL_define_device = 105,            /* define_device  */
  YYSYMBOL_define_device_attachment = 106, /* define_device_attachment  */
  YYSYMBOL_define_maxpartitions = 107,     /* define_maxpartitions  */
  YYSYMBOL_define_maxusers = 108,          /* define_maxusers  */
  YYSYMBOL_define_makeoptions = 109,       /* define_makeoptions  */
  YYSYMBOL_define_pseudo = 110,            /* define_pseudo  */
  YYSYMBOL_define_pseudodev = 111,         /* define_pseudodev  */
  YYSYMBOL_define_major = 112,             /* define_major  */
  YYSYMBOL_define_version = 113,           /* define_version  */
  YYSYMBOL_fopts = 114,                    /* fopts  */
  YYSYMBOL_fflags = 115,                   /* fflags  */
  YYSYMBOL_fflag = 116,                    /* fflag  */
  YYSYMBOL_rule = 117,                     /* rule  */
  YYSYMBOL_oflags = 118,                   /* oflags  */
  YYSYMBOL_oflag = 119,                    /* oflag  */
  YYSYMBOL_device_major_char = 120,        /* device_major_char  */
  YYSYMBOL_device_major_block = 121,       /* device_major_block  */
  YYSYMBOL_devnodes = 122,                 /* devnodes  */
  YYSYMBOL_devnodetype = 123,              /* devnodetype  */
  YYSYMBOL_devnode_dims = 124,             /* devnode_dims  */
  YYSYMBOL_devnodeflags = 125,             /* devnodeflags  */
  YYSYMBOL_deffses = 126,                  /* deffses  */
  YYSYMBOL_deffs = 127,                    /* deffs  */
  YYSYMBOL_interface_opt = 128,            /* interface_opt  */
  YYSYMBOL_loclist = 129,                  /* loclist  */
  YYSYMBOL_locdef = 130,                   /* locdef  */
  YYSYMBOL_locname = 131,                  /* locname  */
  YYSYMBOL_locdefault = 132,               /* locdefault  */
  YYSYMBOL_locdefaults = 133,              /* locdefaults  */
  YYSYMBOL_depend_list = 134,              /* depend_list  */
  YYSYMBOL_depends = 135,                  /* depends  */
  YYSYMBOL_depend = 136,                   /* depend  */
  YYSYMBOL_optdepend_list = 137,           /* optdepend_list  */
  YYSYMBOL_optdepends = 138,               /* optdepends  */
  YYSYMBOL_optdepend = 139,                /* optdepend  */
  YYSYMBOL_atlist = 140,                   /* atlist  */
  YYSYMBOL_atname = 141,                   /* atname  */
  YYSYMBOL_defopts = 142,                  /* defopts  */
  YYSYMBOL_defopt = 143,                   /* defopt  */
  YYSYMBOL_condmkopt_list = 144,           /* condmkopt_list  */
  YYSYMBOL_condmkoption = 145,             /* condmkoption  */
  YYSYMBOL_devbase = 146,                  /* devbase  */
  YYSYMBOL_devattach_opt = 147,            /* devattach_opt  */
  YYSYMBOL_majorlist = 148,                /* majorlist  */
  YYSYMBOL_majordef = 149,                 /* majordef  */
  YYSYMBOL_int32 = 150,                    /* int32  */
  YYSYMBOL_selection_part = 151,           /* selection_part  */
  YYSYMBOL_selections = 152,               /* selections  */
  YYSYMBOL_selection = 153,                /* selection  */
  YYSYMBOL_select_attr = 154,              /* select_attr  */
  YYSYMBOL_select_no_attr = 155,           /* select_no_attr  */
  YYSYMBOL_select_no_filesystems = 156,    /* select_no_filesystems  */
  YYSYMBOL_157_1 = 157,                    /* $@1  */
  YYSYMBOL_select_filesystems = 158,       /* select_filesystems  */
  YYSYMBOL_select_no_makeoptions = 159,    /* select_no_makeoptions  */
  YYSYMBOL_160_2 = 160,                    /* $@2  */
  YYSYMBOL_select_makeoptions = 161,       /* select_makeoptions  */
  YYSYMBOL_select_no_options = 162,        /* select_no_options  */
  YYSYMBOL_163_3 = 163,                    /* $@3  */
  YYSYMBOL_select_options = 164,           /* select_options  */
  YYSYMBOL_select_maxusers = 165,          /* select_maxusers  */
  YYSYMBOL_select_ident = 166,             /* select_ident  */
  YYSYMBOL_select_no_ident = 167,          /* select_no_ident  */
  YYSYMBOL_select_config = 168,            /* select_config  */
  YYSYMBOL_select_no_config = 169,         /* select_no_config  */
  YYSYMBOL_select_no_pseudodev = 170,      /* select_no_pseudodev  */
  YYSYMBOL_select_pseudodev = 171,         /* select_pseudodev  */
  YYSYMBOL_select_pseudoroot = 172,        /* select_pseudoroot  */
  YYSYMBOL_select_no_device_instance_attachment = 173, /* select_no_device_instance_attachment  */
  YYSYMBOL_select_no_device_attachment = 174, /* select_no_device_attachment  */
  YYSYMBOL_select_no_device_instance = 175, /* select_no_device_instance  */
  YYSYMBOL_select_device_instance = 176,   /* select_device_instance  */
  YYSYMBOL_fs_list = 177,                  /* fs_list  */
  YYSYMBOL_fsoption = 178,                 /* fsoption  */
  YYSYMBOL_no_fs_list = 179,               /* no_fs_list  */
  YYSYMBOL_no_fsoption = 180,              /* no_fsoption  */
  YYSYMBOL_mkopt_list = 181,               /* mkopt_list  */
  YYSYMBOL_mkoption = 182,                 /* mkoption  */
  YYSYMBOL_no_mkopt_list = 183,            /* no_mkopt_list  */
  YYSYMBOL_no_mkoption = 184,              /* no_mkoption  */
  YYSYMBOL_opt_list = 185,                 /* opt_list  */
  YYSYMBOL_option = 186,                   /* option  */
  YYSYMBOL_no_opt_list = 187,              /* no_opt_list  */
  YYSYMBOL_no_option = 188,                /* no_option  */
  YYSYMBOL_conf = 189,                     /* conf  */
  YYSYMBOL_root_spec = 190,                /* root_spec  */
  YYSYMBOL_dev_spec = 191,                 /* dev_spec  */
  YYSYMBOL_major_minor = 192,              /* major_minor  */
  YYSYMBOL_fs_spec = 193,                  /* fs_spec  */
  YYSYMBOL_sysparam_list = 194,            /* sysparam_list  */
  YYSYMBOL_sysparam = 195,                 /* sysparam  */
  YYSYMBOL_npseudo = 196,                  /* npseudo  */
  YYSYMBOL_device_instance = 197,          /* device_instance  */
  YYSYMBOL_attachment = 198,               /* attachment  */
  YYSYMBOL_locators = 199,                 /* locators  */
  YYSYMBOL_locator = 200,                  /* locator  */
  YYSYMBOL_device_flags = 201,             /* device_flags  */
  YYSYMBOL_condexpr = 202,                 /* condexpr  */
  YYSYMBOL_cond_or_expr = 203,             /* cond_or_expr  */
  YYSYMBOL_cond_and_expr = 204,            /* cond_and_expr  */
  YYSYMBOL_cond_prefix_expr = 205,         /* cond_prefix_expr  */
  YYSYMBOL_cond_base_expr = 206,           /* cond_base_expr  */
  YYSYMBOL_condatom = 207,                 /* condatom  */
  YYSYMBOL_mkvarname = 208,                /* mkvarname  */
  YYSYMBOL_optfile_opt = 209,              /* optfile_opt  */
  YYSYMBOL_filename = 210,                 /* filename  */
  YYSYMBOL_value = 211,                    /* value  */
  YYSYMBOL_stringvalue = 212,              /* stringvalue  */
  YYSYMBOL_values = 213,                   /* values  */
  YYSYMBOL_signed_number = 214,            /* signed_number  */
  YYSYMBOL_on_opt = 215                    /* on_opt  */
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
typedef yytype_int16 yy_state_t;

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

#if !defined yyoverflow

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
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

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
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   346

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  81
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  135
/* YYNRULES -- Number of rules.  */
#define YYNRULES  266
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  415

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   319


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
      65,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    77,     2,     2,     2,     2,    76,     2,
      78,    79,    74,     2,    68,    80,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    70,     2,
       2,    69,     2,    73,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    71,     2,    72,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    66,    75,    67,     2,     2,     2,     2,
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
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   268,   268,   272,   274,   279,   280,   281,   286,   287,
     288,   289,   290,   295,   296,   300,   301,   312,   320,   322,
     323,   324,   325,   330,   331,   332,   333,   334,   335,   336,
     337,   338,   339,   340,   341,   342,   343,   344,   345,   346,
     347,   348,   349,   350,   351,   352,   357,   362,   367,   376,
     377,   381,   382,   383,   387,   391,   395,   400,   405,   410,
     414,   419,   424,   429,   434,   439,   443,   448,   453,   458,
     463,   467,   472,   473,   478,   479,   484,   485,   490,   491,
     496,   497,   502,   507,   508,   513,   514,   519,   520,   521,
     526,   527,   532,   533,   544,   549,   550,   555,   560,   561,
     562,   572,   573,   582,   583,   584,   585,   586,   588,   594,
     595,   600,   605,   610,   611,   616,   617,   622,   627,   628,
     633,   634,   639,   645,   646,   651,   652,   657,   658,   663,
     664,   665,   666,   671,   672,   677,   682,   687,   688,   694,
     695,   700,   704,   720,   724,   726,   727,   728,   733,   734,
     735,   736,   737,   738,   739,   740,   741,   742,   743,   744,
     745,   746,   747,   748,   749,   750,   751,   752,   753,   757,
     761,   765,   765,   769,   773,   773,   777,   781,   781,   785,
     789,   793,   797,   801,   806,   810,   814,   818,   822,   827,
     831,   835,   841,   842,   847,   852,   853,   858,   864,   865,
     870,   871,   876,   877,   883,   888,   889,   894,   895,   900,
     901,   906,   911,   922,   923,   928,   931,   934,   937,   942,
     947,   948,   949,   953,   955,   960,   965,   966,   971,   972,
     977,   978,   979,   984,   985,   990,   991,   996,   997,  1015,
    1019,  1020,  1024,  1025,  1029,  1035,  1036,  1037,  1042,  1053,
    1054,  1059,  1060,  1065,  1066,  1071,  1072,  1073,  1074,  1084,
    1085,  1091,  1092,  1097,  1098,  1102,  1104
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "AND", "AT", "ATTACH",
  "BLOCK", "BUILD", "CHAR", "COLONEQ", "COMPILE_WITH", "CONFIG", "DEFFS",
  "DEFINE", "DEFOPT", "DEFPARAM", "DEFFLAG", "DEFPSEUDO", "DEFPSEUDODEV",
  "DEVICE", "DEVCLASS", "DUMPS", "DEVICE_MAJOR", "ENDFILE", "XFILE",
  "FILE_SYSTEM", "FLAGS", "IDENT", "IOCONF", "LINKZERO", "XMACHINE",
  "MAJOR", "MAKEOPTIONS", "MAXUSERS", "MAXPARTITIONS", "MINOR",
  "MKFLAGVAR", "NEEDS_COUNT", "NEEDS_FLAG", "NO", "CNO", "XOBJECT",
  "OBSOLETE", "ON", "OPTIONS", "PACKAGE", "PLUSEQ", "PREFIX",
  "BUILDPREFIX", "PSEUDO_DEVICE", "PSEUDO_ROOT", "ROOT", "SELECT",
  "SINGLE", "SOURCE", "TYPE", "VECTOR", "VERSION", "WITH", "NUMBER",
  "PATHNAME", "QSTRING", "WORD", "EMPTYSTRING", "ENDDEFS", "'\\n'", "'{'",
  "'}'", "','", "'='", "':'", "'['", "']'", "'?'", "'*'", "'|'", "'&'",
  "'!'", "'('", "')'", "'-'", "$accept", "configuration", "topthings",
  "topthing", "machine_spec", "subarches", "no", "definition_part",
  "definitions", "definition", "define_file", "define_object",
  "define_device_major", "define_prefix", "define_buildprefix",
  "define_devclass", "define_filesystems", "define_attribute",
  "define_option", "define_flag", "define_flag_mkvar",
  "define_obsolete_flag", "define_param", "define_obsolete_param",
  "define_device", "define_device_attachment", "define_maxpartitions",
  "define_maxusers", "define_makeoptions", "define_pseudo",
  "define_pseudodev", "define_major", "define_version", "fopts", "fflags",
  "fflag", "rule", "oflags", "oflag", "device_major_char",
  "device_major_block", "devnodes", "devnodetype", "devnode_dims",
  "devnodeflags", "deffses", "deffs", "interface_opt", "loclist", "locdef",
  "locname", "locdefault", "locdefaults", "depend_list", "depends",
  "depend", "optdepend_list", "optdepends", "optdepend", "atlist",
  "atname", "defopts", "defopt", "condmkopt_list", "condmkoption",
  "devbase", "devattach_opt", "majorlist", "majordef", "int32",
  "selection_part", "selections", "selection", "select_attr",
  "select_no_attr", "select_no_filesystems", "$@1", "select_filesystems",
  "select_no_makeoptions", "$@2", "select_makeoptions",
  "select_no_options", "$@3", "select_options", "select_maxusers",
  "select_ident", "select_no_ident", "select_config", "select_no_config",
  "select_no_pseudodev", "select_pseudodev", "select_pseudoroot",
  "select_no_device_instance_attachment", "select_no_device_attachment",
  "select_no_device_instance", "select_device_instance", "fs_list",
  "fsoption", "no_fs_list", "no_fsoption", "mkopt_list", "mkoption",
  "no_mkopt_list", "no_mkoption", "opt_list", "option", "no_opt_list",
  "no_option", "conf", "root_spec", "dev_spec", "major_minor", "fs_spec",
  "sysparam_list", "sysparam", "npseudo", "device_instance", "attachment",
  "locators", "locator", "device_flags", "condexpr", "cond_or_expr",
  "cond_and_expr", "cond_prefix_expr", "cond_base_expr", "condatom",
  "mkvarname", "optfile_opt", "filename", "value", "stringvalue", "values",
  "signed_number", "on_opt", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-380)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-251)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -380,    33,   107,  -380,  -380,    81,   -10,     9,    81,  -380,
    -380,  -380,  -380,  -380,   -30,     1,    60,    18,  -380,   135,
    -380,  -380,   108,  -380,  -380,  -380,    45,    23,    72,    94,
     112,    81,    81,    81,    72,    72,    72,   123,   127,  -380,
      81,   136,    39,   134,   134,   172,    81,   181,    81,   156,
     134,  -380,  -380,   171,  -380,  -380,  -380,  -380,  -380,  -380,
    -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,
    -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,   113,
     173,   175,   177,   150,   -34,   134,  -380,  -380,   178,   180,
     182,   183,   167,  -380,    71,  -380,   184,  -380,  -380,  -380,
    -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,
    -380,  -380,  -380,  -380,  -380,  -380,  -380,   231,  -380,  -380,
     239,  -380,   -36,  -380,   185,   172,  -380,   172,   172,   185,
     185,   185,  -380,   238,    39,    72,  -380,   186,    39,   187,
    -380,   164,   188,   174,  -380,  -380,  -380,  -380,   134,  -380,
       4,   172,  -380,    39,    81,    81,  -380,  -380,  -380,  -380,
    -380,  -380,  -380,  -380,  -380,   196,  -380,   189,  -380,  -380,
    -380,  -380,  -380,   -32,   190,  -380,   -28,   134,   191,   193,
    -380,   134,  -380,  -380,  -380,   192,   248,  -380,  -380,  -380,
    -380,   194,   197,   249,  -380,   -13,    29,   200,  -380,  -380,
      38,   195,    56,    56,    56,   195,   195,   195,   134,   258,
    -380,  -380,   198,   161,  -380,  -380,   199,    39,  -380,   220,
      39,    39,   134,   147,   147,  -380,  -380,   172,   172,   225,
    -380,   177,   164,   147,   147,   147,   178,  -380,  -380,  -380,
     -13,   207,   208,   209,  -380,  -380,   -13,  -380,   201,  -380,
    -380,  -380,    53,  -380,  -380,   204,  -380,  -380,  -380,  -380,
     170,   206,   211,    35,   213,  -380,  -380,  -380,  -380,  -380,
    -380,  -380,  -380,   134,    39,    37,   134,  -380,    72,  -380,
    -380,   147,   174,  -380,  -380,  -380,  -380,  -380,  -380,   217,
    -380,  -380,   268,   242,   172,   172,  -380,   -22,   260,  -380,
    -380,  -380,  -380,  -380,  -380,  -380,  -380,   214,  -380,  -380,
     216,  -380,  -380,   218,  -380,  -380,  -380,   -14,   223,    29,
     195,   200,    93,  -380,   119,   147,   134,  -380,  -380,   219,
    -380,  -380,   138,   150,  -380,  -380,  -380,  -380,  -380,  -380,
    -380,  -380,   147,  -380,  -380,   229,  -380,  -380,  -380,   234,
    -380,   225,  -380,   207,   208,   209,   134,   125,  -380,  -380,
    -380,  -380,  -380,  -380,   134,   221,  -380,  -380,   222,   213,
    -380,   226,  -380,   224,  -380,  -380,   255,   -37,  -380,   -22,
    -380,  -380,  -380,  -380,  -380,   228,  -380,   227,  -380,   232,
    -380,   241,   262,   243,  -380,  -380,  -380,  -380,   147,   232,
     237,  -380,   235,  -380,  -380,  -380,  -380,  -380,   236,   147,
     245,  -380,   230,  -380,  -380
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
       3,     0,     0,     1,    12,     0,     0,     0,     0,     5,
       4,    18,   254,   253,     0,     0,     0,     0,   144,     0,
       7,    11,     0,     8,     6,     2,     0,     0,     0,     0,
       0,   251,   251,   251,     0,     0,     0,     0,     0,    22,
       0,     0,     0,     0,     0,     0,     0,     0,    50,    53,
       0,    17,    19,     0,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    45,    13,     9,     0,
       0,     0,     0,     0,     0,     0,    15,    16,     0,     0,
       0,     0,   228,   145,     0,   148,     0,   149,   150,   151,
     152,   153,   154,   155,   156,   157,   158,   159,   160,   161,
     162,   163,   164,   165,   166,   167,   168,     0,    21,   136,
       0,    97,   118,    95,    98,     0,   252,     0,     0,    98,
      98,    98,    54,    83,    72,     0,   248,     0,     0,    67,
     133,     0,   239,   240,   242,   244,   245,   142,     0,    65,
     129,    59,   127,    72,   251,   251,    49,    52,    51,    71,
      20,    14,    10,   147,   212,     0,   194,   173,   192,   259,
     260,   181,   249,   248,   176,   198,     0,   180,   207,   179,
     205,   226,   187,   169,   229,     0,     0,   171,   182,   174,
     177,     0,     0,   190,   146,     0,     0,     0,    96,    55,
       0,   113,   118,   118,   118,   113,   113,   113,     0,    85,
      74,    73,     0,     0,   139,   246,     0,     0,   250,     0,
       0,     0,     0,     0,     0,   128,    80,     0,     0,   265,
     223,     0,     0,     0,     0,     0,     0,   227,   186,   184,
       0,     0,     0,     0,   185,   170,     0,   230,   231,   233,
     126,   125,   137,   123,   122,   119,   120,   110,   109,    99,
       0,     0,   101,   104,     0,    56,    57,    61,    58,    68,
      69,    63,    84,     0,    72,    78,     0,    70,     0,   247,
     134,     0,   241,   243,    66,   263,   255,   256,   257,     0,
     131,   258,   130,    47,    62,    60,   266,     0,   183,   193,
     199,   201,   200,   208,   206,   189,   197,   172,   195,   204,
     175,   202,   211,   178,   209,   188,   232,   237,     0,     0,
     113,     0,     0,   100,     0,     0,     0,   103,   117,   114,
     115,    86,    87,     0,    76,    77,    75,    46,   141,   140,
     135,   264,     0,    82,    81,     0,   216,   217,   215,   213,
     218,   265,   224,     0,     0,     0,     0,     0,   234,   191,
     138,   124,    64,   121,     0,     0,   102,   111,     0,     0,
      90,     0,    48,    89,    79,   132,     0,     0,   214,     0,
     196,   203,   210,   238,   235,   261,   236,     0,   105,   106,
     116,     0,     0,     0,   221,   222,   220,   225,     0,     0,
       0,   107,    92,    91,    94,    88,   219,   262,     0,     0,
       0,   108,     0,    93,   112
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,   272,
    -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,
    -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,
    -380,  -380,  -380,  -150,  -380,  -380,  -380,  -380,  -380,  -380,
    -380,  -380,  -380,  -380,  -380,  -380,   202,    90,   -18,  -380,
      47,   -12,   -90,  -190,  -380,   -58,    20,  -380,    -9,  -380,
      -5,   -96,  -149,  -380,    98,   179,  -380,  -380,    40,   -43,
    -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,
    -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,  -380,
    -380,  -380,  -380,  -380,  -380,  -380,  -380,    85,  -380,   -33,
    -380,    87,  -380,   -31,  -380,    86,  -380,   -38,  -380,  -380,
     -54,  -380,  -380,  -380,  -380,  -380,    49,  -127,  -380,  -380,
    -380,  -130,  -380,   106,   109,  -380,   203,   205,   -27,   155,
    -213,    -6,  -379,  -380,   -23
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     1,     2,    10,    11,    79,    94,    18,    19,    53,
      54,    55,    56,    57,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    70,    71,    72,    73,
      74,    75,    76,   210,   275,   336,   337,   293,   344,   209,
     274,   372,   373,   403,   405,   122,   123,   201,   261,   262,
     263,   327,   401,   265,   329,   330,   199,   255,   256,   252,
     253,   151,   152,   139,   140,   212,   320,   213,   214,   222,
      25,    26,    96,    97,    98,    99,   241,   100,   101,   242,
     102,   103,   243,   104,   105,   106,   107,   108,   109,   110,
     111,   112,   113,   114,   115,   116,   167,   168,   307,   308,
     174,   175,   310,   311,   179,   180,   313,   314,   165,   230,
     349,   350,   378,   298,   352,   238,   117,   249,   317,   358,
     359,   141,   142,   143,   144,   145,   146,   176,   125,   126,
     385,   171,   386,   291,   297
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
     148,   149,   225,   226,   211,   127,   128,   159,   216,   345,
     290,   292,   356,   223,  -250,   269,   270,   271,   233,   407,
     301,   302,   303,   211,   394,   395,   121,   172,   173,   202,
     412,   203,   204,     3,   197,    20,   396,  -250,   247,   346,
     347,   234,   177,   137,   138,  -143,    80,   333,   357,   248,
      28,   348,    15,   225,   225,   225,    81,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    21,    38,   340,    40,
      82,    16,    83,   224,   334,   335,    41,    84,    85,    44,
     250,    45,   185,    24,    86,    87,    46,    47,   118,    88,
     186,   251,    48,    49,    89,    90,   187,    91,   188,   257,
     258,   136,    50,   189,   325,   259,   326,    92,     4,   260,
      93,   318,   367,   305,     5,   190,   137,   138,   150,   315,
     191,   319,    22,   192,   332,    23,   197,   227,   228,   375,
     362,   294,   295,    92,   119,     6,    27,     7,   237,   182,
      28,    12,    13,   193,   211,   225,   225,    29,    30,    31,
      32,    33,    34,    35,    36,    37,   121,    38,    39,    40,
      14,     8,   325,    17,   364,   272,    41,    42,    43,    44,
      77,    45,     9,    78,   124,   161,    46,    47,   162,   284,
     257,   258,    48,    49,   285,   132,   286,   287,   288,   133,
     260,   370,    50,   147,   371,   134,   154,   155,   384,    51,
      52,   153,   135,   156,   158,   289,   285,   120,   286,   287,
     288,   169,   170,   129,   130,   131,    12,    13,   157,   205,
     206,   207,   266,   267,   268,   172,   218,   289,   277,   278,
     331,   257,   258,   338,   150,   195,   160,   164,   163,   166,
     178,   184,   181,   196,    92,   183,   208,   229,   136,   194,
     221,   200,   240,   246,   239,   217,   244,   231,   232,   245,
     235,   236,   254,   220,   273,   264,   281,   276,   296,   306,
     309,   312,   321,   323,   316,   328,   341,   342,   279,   324,
     343,   351,   353,   368,   354,   360,   355,   369,   376,   377,
     393,   404,   392,   388,   389,   391,   398,   414,    95,   399,
     402,   400,   406,   409,   413,   410,   366,   322,   411,   408,
     365,   390,   363,   383,   361,   280,   299,   382,   339,   300,
     380,   387,   304,   381,   198,   397,   282,   374,   379,     0,
     283,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     215,     0,     0,     0,     0,     0,   219
};

static const yytype_int16 yycheck[] =
{
      43,    44,   151,   153,   134,    32,    33,    50,   138,    31,
     223,   224,    26,     9,    46,   205,   206,   207,    46,   398,
     233,   234,   235,   153,    61,    62,    62,    61,    62,   125,
     409,   127,   128,     0,    70,    65,    73,    69,    51,    61,
      62,    69,    85,    77,    78,     0,     1,    10,    62,    62,
       5,    73,    62,   202,   203,   204,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    65,    22,   281,    24,
      25,    62,    27,    69,    37,    38,    31,    32,    33,    34,
      51,    36,    11,    65,    39,    40,    41,    42,    65,    44,
      19,    62,    47,    48,    49,    50,    25,    52,    27,    61,
      62,    62,    57,    32,    69,    67,    71,    62,     1,    71,
      65,    58,   325,   240,     7,    44,    77,    78,    62,   246,
      49,    68,    62,    52,   274,    65,    70,   154,   155,   342,
     320,   227,   228,    62,    62,    28,     1,    30,   181,    90,
       5,    60,    61,    94,   274,   294,   295,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    62,    22,    23,    24,
       5,    54,    69,     8,    71,   208,    31,    32,    33,    34,
      62,    36,    65,    65,    62,    62,    41,    42,    65,   222,
      61,    62,    47,    48,    59,    62,    61,    62,    63,    62,
      71,    53,    57,    59,    56,    40,    15,    16,    73,    64,
      65,    46,    66,    48,    49,    80,    59,    28,    61,    62,
      63,    61,    62,    34,    35,    36,    60,    61,    62,   129,
     130,   131,   202,   203,   204,    61,    62,    80,    67,    68,
     273,    61,    62,   276,    62,     4,    65,    62,    65,    62,
      62,    74,    62,     4,    62,    62,     8,    51,    62,    65,
      76,    66,     4,     4,    62,    68,    62,    68,    68,    62,
      69,    68,    62,    75,     6,    70,    46,    69,    43,    62,
      62,    62,    68,    67,    73,    62,    59,     9,    79,    68,
      38,    21,    68,   326,    68,    62,    68,    68,    59,    55,
      35,    29,    68,    72,    72,    69,    68,    67,    26,    72,
      59,    69,    59,    66,    59,    70,   324,   260,    72,   399,
     322,   369,   321,   356,   319,   217,   231,   355,   278,   232,
     353,   364,   236,   354,   122,   379,   220,   333,   351,    -1,
     221,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     137,    -1,    -1,    -1,    -1,    -1,   141
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    82,    83,     0,     1,     7,    28,    30,    54,    65,
      84,    85,    60,    61,   210,    62,    62,   210,    88,    89,
      65,    65,    62,    65,    65,   151,   152,     1,     5,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    22,    23,
      24,    31,    32,    33,    34,    36,    41,    42,    47,    48,
      57,    64,    65,    90,    91,    92,    93,    94,    95,    96,
      97,    98,    99,   100,   101,   102,   103,   104,   105,   106,
     107,   108,   109,   110,   111,   112,   113,    62,    65,    86,
       1,    11,    25,    27,    32,    33,    39,    40,    44,    49,
      50,    52,    62,    65,    87,    90,   153,   154,   155,   156,
     158,   159,   161,   162,   164,   165,   166,   167,   168,   169,
     170,   171,   172,   173,   174,   175,   176,   197,    65,    62,
     146,    62,   126,   127,    62,   209,   210,   209,   209,   146,
     146,   146,    62,    62,   210,    66,    62,    77,    78,   144,
     145,   202,   203,   204,   205,   206,   207,    59,   150,   150,
      62,   142,   143,   210,    15,    16,   210,    62,   210,   150,
      65,    62,    65,    65,    62,   189,    62,   177,   178,    61,
      62,   212,    61,    62,   181,   182,   208,   150,    62,   185,
     186,    62,   197,    62,    74,    11,    19,    25,    27,    32,
      44,    49,    52,   197,    65,     4,     4,    70,   127,   137,
      66,   128,   142,   142,   142,   128,   128,   128,     8,   120,
     114,   202,   146,   148,   149,   207,   202,    68,    62,   208,
      75,    76,   150,     9,    69,   143,   114,   209,   209,    51,
     190,    68,    68,    46,    69,    69,    68,   150,   196,    62,
       4,   157,   160,   163,    62,    62,     4,    51,    62,   198,
      51,    62,   140,   141,    62,   138,   139,    61,    62,    67,
      71,   129,   130,   131,    70,   134,   137,   137,   137,   134,
     134,   134,   150,     6,   121,   115,    69,    67,    68,    79,
     145,    46,   204,   205,   150,    59,    61,    62,    63,    80,
     211,   214,   211,   118,   142,   142,    43,   215,   194,   178,
     182,   211,   211,   211,   186,   198,    62,   179,   180,    62,
     183,   184,    62,   187,   188,   198,    73,   199,    58,    68,
     147,    68,   131,    67,    68,    69,    71,   132,    62,   135,
     136,   150,   114,    10,    37,    38,   116,   117,   150,   149,
     211,    59,     9,    38,   119,    31,    61,    62,    73,   191,
     192,    21,   195,    68,    68,    68,    26,    62,   200,   201,
      62,   141,   134,   139,    71,   132,   129,   211,   150,    68,
      53,    56,   122,   123,   212,   211,    59,    55,   193,   215,
     180,   184,   188,   150,    73,   211,   213,   150,    72,    72,
     136,    69,    68,    35,    61,    62,    73,   191,    68,    72,
      69,   133,    59,   124,    29,   125,    59,   213,   133,    66,
      70,    72,   213,    59,    67
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_uint8 yyr1[] =
{
       0,    81,    82,    83,    83,    84,    84,    84,    85,    85,
      85,    85,    85,    86,    86,    87,    87,    88,    89,    89,
      89,    89,    89,    90,    90,    90,    90,    90,    90,    90,
      90,    90,    90,    90,    90,    90,    90,    90,    90,    90,
      90,    90,    90,    90,    90,    90,    91,    92,    93,    94,
      94,    95,    95,    95,    96,    97,    98,    99,   100,   101,
     102,   103,   104,   105,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   114,   115,   115,   116,   116,   117,   117,
     118,   118,   119,   120,   120,   121,   121,   122,   122,   122,
     123,   123,   124,   124,   125,   126,   126,   127,   128,   128,
     128,   129,   129,   130,   130,   130,   130,   130,   130,   131,
     131,   132,   133,   134,   134,   135,   135,   136,   137,   137,
     138,   138,   139,   140,   140,   141,   141,   142,   142,   143,
     143,   143,   143,   144,   144,   145,   146,   147,   147,   148,
     148,   149,   150,   151,   152,   152,   152,   152,   153,   153,
     153,   153,   153,   153,   153,   153,   153,   153,   153,   153,
     153,   153,   153,   153,   153,   153,   153,   153,   153,   154,
     155,   157,   156,   158,   160,   159,   161,   163,   162,   164,
     165,   166,   167,   168,   169,   170,   171,   172,   173,   174,
     175,   176,   177,   177,   178,   179,   179,   180,   181,   181,
     182,   182,   183,   183,   184,   185,   185,   186,   186,   187,
     187,   188,   189,   190,   190,   191,   191,   191,   191,   192,
     193,   193,   193,   194,   194,   195,   196,   196,   197,   197,
     198,   198,   198,   199,   199,   200,   200,   201,   201,   202,
     203,   203,   204,   204,   205,   206,   206,   206,   207,   208,
     208,   209,   209,   210,   210,   211,   211,   211,   211,   212,
     212,   213,   213,   214,   214,   215,   215
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     4,     0,     2,     1,     3,     3,     3,     4,
       5,     3,     1,     1,     2,     1,     1,     2,     0,     2,
       3,     3,     2,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     5,     4,     6,     2,
       1,     2,     2,     1,     2,     3,     4,     4,     4,     2,
       4,     4,     4,     4,     6,     2,     4,     2,     4,     4,
       4,     2,     0,     1,     0,     2,     1,     1,     0,     2,
       0,     2,     1,     0,     2,     0,     2,     0,     3,     1,
       1,     3,     1,     3,     1,     1,     2,     1,     0,     2,
       3,     1,     3,     2,     1,     4,     4,     5,     7,     1,
       1,     2,     4,     0,     2,     1,     3,     1,     0,     2,
       1,     3,     1,     1,     3,     1,     1,     1,     2,     1,
       3,     3,     5,     1,     3,     4,     1,     0,     2,     1,
       3,     3,     1,     1,     0,     2,     3,     3,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     2,
       3,     0,     4,     2,     0,     4,     2,     0,     4,     2,
       2,     2,     2,     4,     3,     3,     3,     2,     4,     4,
       2,     5,     1,     3,     1,     1,     3,     1,     1,     3,
       3,     3,     1,     3,     1,     1,     3,     1,     3,     1,
       3,     1,     1,     3,     4,     1,     1,     1,     1,     4,
       2,     2,     2,     0,     2,     3,     0,     1,     1,     2,
       1,     1,     2,     0,     2,     2,     2,     0,     2,     1,
       1,     3,     1,     3,     1,     1,     2,     3,     1,     1,
       1,     0,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     3,     1,     2,     0,     1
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




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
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
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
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
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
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






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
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

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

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

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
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
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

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


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 6: /* topthing: SOURCE filename '\n'  */
#line 280 "gram.y"
                                        { if (!srcdir) srcdir = (yyvsp[-1].str); }
#line 1759 "gram.c"
    break;

  case 7: /* topthing: BUILD filename '\n'  */
#line 281 "gram.y"
                                        { if (!builddir) builddir = (yyvsp[-1].str); }
#line 1765 "gram.c"
    break;

  case 8: /* machine_spec: XMACHINE WORD '\n'  */
#line 286 "gram.y"
                                                { setmachine((yyvsp[-1].str),NULL,NULL,0); }
#line 1771 "gram.c"
    break;

  case 9: /* machine_spec: XMACHINE WORD WORD '\n'  */
#line 287 "gram.y"
                                                { setmachine((yyvsp[-2].str),(yyvsp[-1].str),NULL,0); }
#line 1777 "gram.c"
    break;

  case 10: /* machine_spec: XMACHINE WORD WORD subarches '\n'  */
#line 288 "gram.y"
                                                { setmachine((yyvsp[-3].str),(yyvsp[-2].str),(yyvsp[-1].list),0); }
#line 1783 "gram.c"
    break;

  case 11: /* machine_spec: IOCONF WORD '\n'  */
#line 289 "gram.y"
                                                { setmachine((yyvsp[-1].str),NULL,NULL,1); }
#line 1789 "gram.c"
    break;

  case 12: /* machine_spec: error  */
#line 290 "gram.y"
                { stop("cannot proceed without machine or ioconf specifier"); }
#line 1795 "gram.c"
    break;

  case 13: /* subarches: WORD  */
#line 295 "gram.y"
                                        { (yyval.list) = new_n((yyvsp[0].str)); }
#line 1801 "gram.c"
    break;

  case 14: /* subarches: subarches WORD  */
#line 296 "gram.y"
                                        { (yyval.list) = new_nx((yyvsp[0].str), (yyvsp[-1].list)); }
#line 1807 "gram.c"
    break;

  case 15: /* no: NO  */
#line 300 "gram.y"
                { (yyval.i32) = 0; }
#line 1813 "gram.c"
    break;

  case 16: /* no: CNO  */
#line 301 "gram.y"
                { (yyval.i32) = 1; }
#line 1819 "gram.c"
    break;

  case 17: /* definition_part: definitions ENDDEFS  */
#line 312 "gram.y"
                                        {
		CFGDBG(1, "ENDDEFS");
		check_maxpart();
		check_version();
	}
#line 1829 "gram.c"
    break;

  case 20: /* definitions: definitions definition '\n'  */
#line 323 "gram.y"
                                        { wrap_continue(); }
#line 1835 "gram.c"
    break;

  case 21: /* definitions: definitions error '\n'  */
#line 324 "gram.y"
                                        { wrap_cleanup(); }
#line 1841 "gram.c"
    break;

  case 22: /* definitions: definitions ENDFILE  */
#line 325 "gram.y"
                                        { enddefs(); checkfiles(); }
#line 1847 "gram.c"
    break;

  case 46: /* define_file: XFILE filename fopts fflags rule  */
#line 357 "gram.y"
                                                { addfile((yyvsp[-3].str), (yyvsp[-2].condexpr), (yyvsp[-1].flag), (yyvsp[0].str)); }
#line 1853 "gram.c"
    break;

  case 47: /* define_object: XOBJECT filename fopts oflags  */
#line 362 "gram.y"
                                        { addfile((yyvsp[-2].str), (yyvsp[-1].condexpr), (yyvsp[0].flag), NULL); }
#line 1859 "gram.c"
    break;

  case 48: /* define_device_major: DEVICE_MAJOR WORD device_major_char device_major_block fopts devnodes  */
#line 368 "gram.y"
                                        {
		adddevm((yyvsp[-4].str), (yyvsp[-3].devmajor), (yyvsp[-2].devmajor), (yyvsp[-1].condexpr), (yyvsp[0].list));
		do_devsw = 1;
	}
#line 1868 "gram.c"
    break;

  case 49: /* define_prefix: PREFIX filename  */
#line 376 "gram.y"
                                        { prefix_push((yyvsp[0].str)); }
#line 1874 "gram.c"
    break;

  case 50: /* define_prefix: PREFIX  */
#line 377 "gram.y"
                                        { prefix_pop(); }
#line 1880 "gram.c"
    break;

  case 51: /* define_buildprefix: BUILDPREFIX filename  */
#line 381 "gram.y"
                                        { buildprefix_push((yyvsp[0].str)); }
#line 1886 "gram.c"
    break;

  case 52: /* define_buildprefix: BUILDPREFIX WORD  */
#line 382 "gram.y"
                                        { buildprefix_push((yyvsp[0].str)); }
#line 1892 "gram.c"
    break;

  case 53: /* define_buildprefix: BUILDPREFIX  */
#line 383 "gram.y"
                                        { buildprefix_pop(); }
#line 1898 "gram.c"
    break;

  case 54: /* define_devclass: DEVCLASS WORD  */
#line 387 "gram.y"
                                        { (void)defdevclass((yyvsp[0].str), NULL, NULL, 1); }
#line 1904 "gram.c"
    break;

  case 55: /* define_filesystems: DEFFS deffses optdepend_list  */
#line 391 "gram.y"
                                        { deffilesystem((yyvsp[-1].list), (yyvsp[0].list)); }
#line 1910 "gram.c"
    break;

  case 56: /* define_attribute: DEFINE WORD interface_opt depend_list  */
#line 396 "gram.y"
                                        { (void)defattr0((yyvsp[-2].str), (yyvsp[-1].loclist), (yyvsp[0].attrlist), 0); }
#line 1916 "gram.c"
    break;

  case 57: /* define_option: DEFOPT optfile_opt defopts optdepend_list  */
#line 401 "gram.y"
                                        { defoption((yyvsp[-2].str), (yyvsp[-1].defoptlist), (yyvsp[0].list)); }
#line 1922 "gram.c"
    break;

  case 58: /* define_flag: DEFFLAG optfile_opt defopts optdepend_list  */
#line 406 "gram.y"
                                        { defflag((yyvsp[-2].str), (yyvsp[-1].defoptlist), (yyvsp[0].list), 0); }
#line 1928 "gram.c"
    break;

  case 59: /* define_flag_mkvar: MKFLAGVAR defopts  */
#line 411 "gram.y"
                                        { mkflagvar((yyvsp[0].defoptlist)); }
#line 1934 "gram.c"
    break;

  case 60: /* define_obsolete_flag: OBSOLETE DEFFLAG optfile_opt defopts  */
#line 415 "gram.y"
                                        { defflag((yyvsp[-1].str), (yyvsp[0].defoptlist), NULL, 1); }
#line 1940 "gram.c"
    break;

  case 61: /* define_param: DEFPARAM optfile_opt defopts optdepend_list  */
#line 420 "gram.y"
                                        { defparam((yyvsp[-2].str), (yyvsp[-1].defoptlist), (yyvsp[0].list), 0); }
#line 1946 "gram.c"
    break;

  case 62: /* define_obsolete_param: OBSOLETE DEFPARAM optfile_opt defopts  */
#line 425 "gram.y"
                                        { defparam((yyvsp[-1].str), (yyvsp[0].defoptlist), NULL, 1); }
#line 1952 "gram.c"
    break;

  case 63: /* define_device: DEVICE devbase interface_opt depend_list  */
#line 430 "gram.y"
                                        { defdev((yyvsp[-2].devb), (yyvsp[-1].loclist), (yyvsp[0].attrlist), 0); }
#line 1958 "gram.c"
    break;

  case 64: /* define_device_attachment: ATTACH devbase AT atlist devattach_opt depend_list  */
#line 435 "gram.y"
                                        { defdevattach((yyvsp[-1].deva), (yyvsp[-4].devb), (yyvsp[-2].list), (yyvsp[0].attrlist)); }
#line 1964 "gram.c"
    break;

  case 65: /* define_maxpartitions: MAXPARTITIONS int32  */
#line 439 "gram.y"
                                        { maxpartitions = (yyvsp[0].i32); }
#line 1970 "gram.c"
    break;

  case 66: /* define_maxusers: MAXUSERS int32 int32 int32  */
#line 444 "gram.y"
                                        { setdefmaxusers((yyvsp[-2].i32), (yyvsp[-1].i32), (yyvsp[0].i32)); }
#line 1976 "gram.c"
    break;

  case 68: /* define_pseudo: DEFPSEUDO devbase interface_opt depend_list  */
#line 454 "gram.y"
                                        { defdev((yyvsp[-2].devb), (yyvsp[-1].loclist), (yyvsp[0].attrlist), 1); }
#line 1982 "gram.c"
    break;

  case 69: /* define_pseudodev: DEFPSEUDODEV devbase interface_opt depend_list  */
#line 459 "gram.y"
                                        { defdev((yyvsp[-2].devb), (yyvsp[-1].loclist), (yyvsp[0].attrlist), 2); }
#line 1988 "gram.c"
    break;

  case 71: /* define_version: VERSION int32  */
#line 467 "gram.y"
                                { setversion((yyvsp[0].i32)); }
#line 1994 "gram.c"
    break;

  case 72: /* fopts: %empty  */
#line 472 "gram.y"
                                        { (yyval.condexpr) = NULL; }
#line 2000 "gram.c"
    break;

  case 73: /* fopts: condexpr  */
#line 473 "gram.y"
                                        { (yyval.condexpr) = (yyvsp[0].condexpr); }
#line 2006 "gram.c"
    break;

  case 74: /* fflags: %empty  */
#line 478 "gram.y"
                                        { (yyval.flag) = 0; }
#line 2012 "gram.c"
    break;

  case 75: /* fflags: fflags fflag  */
#line 479 "gram.y"
                                        { (yyval.flag) = (yyvsp[-1].flag) | (yyvsp[0].flag); }
#line 2018 "gram.c"
    break;

  case 76: /* fflag: NEEDS_COUNT  */
#line 484 "gram.y"
                                        { (yyval.flag) = FI_NEEDSCOUNT; }
#line 2024 "gram.c"
    break;

  case 77: /* fflag: NEEDS_FLAG  */
#line 485 "gram.y"
                                        { (yyval.flag) = FI_NEEDSFLAG; }
#line 2030 "gram.c"
    break;

  case 78: /* rule: %empty  */
#line 490 "gram.y"
                                        { (yyval.str) = NULL; }
#line 2036 "gram.c"
    break;

  case 79: /* rule: COMPILE_WITH stringvalue  */
#line 491 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2042 "gram.c"
    break;

  case 80: /* oflags: %empty  */
#line 496 "gram.y"
                                        { (yyval.flag) = 0; }
#line 2048 "gram.c"
    break;

  case 81: /* oflags: oflags oflag  */
#line 497 "gram.y"
                                        { (yyval.flag) = (yyvsp[-1].flag) | (yyvsp[0].flag); }
#line 2054 "gram.c"
    break;

  case 82: /* oflag: NEEDS_FLAG  */
#line 502 "gram.y"
                                        { (yyval.flag) = FI_NEEDSFLAG; }
#line 2060 "gram.c"
    break;

  case 83: /* device_major_char: %empty  */
#line 507 "gram.y"
                                        { (yyval.devmajor) = -1; }
#line 2066 "gram.c"
    break;

  case 84: /* device_major_char: CHAR int32  */
#line 508 "gram.y"
                                        { (yyval.devmajor) = (yyvsp[0].i32); }
#line 2072 "gram.c"
    break;

  case 85: /* device_major_block: %empty  */
#line 513 "gram.y"
                                        { (yyval.devmajor) = -1; }
#line 2078 "gram.c"
    break;

  case 86: /* device_major_block: BLOCK int32  */
#line 514 "gram.y"
                                        { (yyval.devmajor) = (yyvsp[0].i32); }
#line 2084 "gram.c"
    break;

  case 87: /* devnodes: %empty  */
#line 519 "gram.y"
                                        { (yyval.list) = new_s("DEVNODE_DONTBOTHER"); }
#line 2090 "gram.c"
    break;

  case 88: /* devnodes: devnodetype ',' devnodeflags  */
#line 520 "gram.y"
                                        { (yyval.list) = nvcat((yyvsp[-2].list), (yyvsp[0].list)); }
#line 2096 "gram.c"
    break;

  case 89: /* devnodes: devnodetype  */
#line 521 "gram.y"
                                        { (yyval.list) = (yyvsp[0].list); }
#line 2102 "gram.c"
    break;

  case 90: /* devnodetype: SINGLE  */
#line 526 "gram.y"
                                        { (yyval.list) = new_s("DEVNODE_SINGLE"); }
#line 2108 "gram.c"
    break;

  case 91: /* devnodetype: VECTOR '=' devnode_dims  */
#line 527 "gram.y"
                                   { (yyval.list) = nvcat(new_s("DEVNODE_VECTOR"), (yyvsp[0].list)); }
#line 2114 "gram.c"
    break;

  case 92: /* devnode_dims: NUMBER  */
#line 532 "gram.y"
                                        { (yyval.list) = new_i((yyvsp[0].num).val); }
#line 2120 "gram.c"
    break;

  case 93: /* devnode_dims: NUMBER ':' NUMBER  */
#line 533 "gram.y"
                                        {
		struct nvlist *__nv1, *__nv2;

		__nv1 = new_i((yyvsp[-2].num).val);
		__nv2 = new_i((yyvsp[0].num).val);
		(yyval.list) = nvcat(__nv1, __nv2);
	  }
#line 2132 "gram.c"
    break;

  case 94: /* devnodeflags: LINKZERO  */
#line 544 "gram.y"
                                        { (yyval.list) = new_s("DEVNODE_FLAG_LINKZERO");}
#line 2138 "gram.c"
    break;

  case 95: /* deffses: deffs  */
#line 549 "gram.y"
                                        { (yyval.list) = new_n((yyvsp[0].str)); }
#line 2144 "gram.c"
    break;

  case 96: /* deffses: deffses deffs  */
#line 550 "gram.y"
                                        { (yyval.list) = new_nx((yyvsp[0].str), (yyvsp[-1].list)); }
#line 2150 "gram.c"
    break;

  case 97: /* deffs: WORD  */
#line 555 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2156 "gram.c"
    break;

  case 98: /* interface_opt: %empty  */
#line 560 "gram.y"
                                        { (yyval.loclist) = NULL; }
#line 2162 "gram.c"
    break;

  case 99: /* interface_opt: '{' '}'  */
#line 561 "gram.y"
                                        { (yyval.loclist) = present_loclist(NULL); }
#line 2168 "gram.c"
    break;

  case 100: /* interface_opt: '{' loclist '}'  */
#line 562 "gram.y"
                                        { (yyval.loclist) = present_loclist((yyvsp[-1].loclist)); }
#line 2174 "gram.c"
    break;

  case 101: /* loclist: locdef  */
#line 572 "gram.y"
                                        { (yyval.loclist) = (yyvsp[0].loclist); }
#line 2180 "gram.c"
    break;

  case 102: /* loclist: locdef ',' loclist  */
#line 573 "gram.y"
                                        { (yyval.loclist) = (yyvsp[-2].loclist); app((yyvsp[-2].loclist), (yyvsp[0].loclist)); }
#line 2186 "gram.c"
    break;

  case 103: /* locdef: locname locdefault  */
#line 582 "gram.y"
                                        { (yyval.loclist) = MK3(loc, (yyvsp[-1].str), (yyvsp[0].str), 0); }
#line 2192 "gram.c"
    break;

  case 104: /* locdef: locname  */
#line 583 "gram.y"
                                        { (yyval.loclist) = MK3(loc, (yyvsp[0].str), NULL, 0); }
#line 2198 "gram.c"
    break;

  case 105: /* locdef: '[' locname locdefault ']'  */
#line 584 "gram.y"
                                        { (yyval.loclist) = MK3(loc, (yyvsp[-2].str), (yyvsp[-1].str), 1); }
#line 2204 "gram.c"
    break;

  case 106: /* locdef: locname '[' int32 ']'  */
#line 585 "gram.y"
                                { (yyval.loclist) = locarray((yyvsp[-3].str), (yyvsp[-1].i32), NULL, 0); }
#line 2210 "gram.c"
    break;

  case 107: /* locdef: locname '[' int32 ']' locdefaults  */
#line 587 "gram.y"
                                        { (yyval.loclist) = locarray((yyvsp[-4].str), (yyvsp[-2].i32), (yyvsp[0].loclist), 0); }
#line 2216 "gram.c"
    break;

  case 108: /* locdef: '[' locname '[' int32 ']' locdefaults ']'  */
#line 589 "gram.y"
                                        { (yyval.loclist) = locarray((yyvsp[-5].str), (yyvsp[-3].i32), (yyvsp[-1].loclist), 1); }
#line 2222 "gram.c"
    break;

  case 109: /* locname: WORD  */
#line 594 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2228 "gram.c"
    break;

  case 110: /* locname: QSTRING  */
#line 595 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2234 "gram.c"
    break;

  case 111: /* locdefault: '=' value  */
#line 600 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2240 "gram.c"
    break;

  case 112: /* locdefaults: '=' '{' values '}'  */
#line 605 "gram.y"
                                        { (yyval.loclist) = (yyvsp[-1].loclist); }
#line 2246 "gram.c"
    break;

  case 113: /* depend_list: %empty  */
#line 610 "gram.y"
                                        { (yyval.attrlist) = NULL; }
#line 2252 "gram.c"
    break;

  case 114: /* depend_list: ':' depends  */
#line 611 "gram.y"
                                        { (yyval.attrlist) = (yyvsp[0].attrlist); }
#line 2258 "gram.c"
    break;

  case 115: /* depends: depend  */
#line 616 "gram.y"
                                        { (yyval.attrlist) = MK2(attrlist, NULL, (yyvsp[0].attr)); }
#line 2264 "gram.c"
    break;

  case 116: /* depends: depends ',' depend  */
#line 617 "gram.y"
                                        { (yyval.attrlist) = MK2(attrlist, (yyvsp[-2].attrlist), (yyvsp[0].attr)); }
#line 2270 "gram.c"
    break;

  case 117: /* depend: WORD  */
#line 622 "gram.y"
                                        { (yyval.attr) = refattr((yyvsp[0].str)); }
#line 2276 "gram.c"
    break;

  case 118: /* optdepend_list: %empty  */
#line 627 "gram.y"
                                        { (yyval.list) = NULL; }
#line 2282 "gram.c"
    break;

  case 119: /* optdepend_list: ':' optdepends  */
#line 628 "gram.y"
                                        { (yyval.list) = (yyvsp[0].list); }
#line 2288 "gram.c"
    break;

  case 120: /* optdepends: optdepend  */
#line 633 "gram.y"
                                        { (yyval.list) = new_n((yyvsp[0].str)); }
#line 2294 "gram.c"
    break;

  case 121: /* optdepends: optdepends ',' optdepend  */
#line 634 "gram.y"
                                        { (yyval.list) = new_nx((yyvsp[0].str), (yyvsp[-2].list)); }
#line 2300 "gram.c"
    break;

  case 122: /* optdepend: WORD  */
#line 639 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2306 "gram.c"
    break;

  case 123: /* atlist: atname  */
#line 645 "gram.y"
                                        { (yyval.list) = new_n((yyvsp[0].str)); }
#line 2312 "gram.c"
    break;

  case 124: /* atlist: atlist ',' atname  */
#line 646 "gram.y"
                                        { (yyval.list) = new_nx((yyvsp[0].str), (yyvsp[-2].list)); }
#line 2318 "gram.c"
    break;

  case 125: /* atname: WORD  */
#line 651 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2324 "gram.c"
    break;

  case 126: /* atname: ROOT  */
#line 652 "gram.y"
                                        { (yyval.str) = NULL; }
#line 2330 "gram.c"
    break;

  case 127: /* defopts: defopt  */
#line 657 "gram.y"
                                        { (yyval.defoptlist) = (yyvsp[0].defoptlist); }
#line 2336 "gram.c"
    break;

  case 128: /* defopts: defopts defopt  */
#line 658 "gram.y"
                                        { (yyval.defoptlist) = defoptlist_append((yyvsp[0].defoptlist), (yyvsp[-1].defoptlist)); }
#line 2342 "gram.c"
    break;

  case 129: /* defopt: WORD  */
#line 663 "gram.y"
                                        { (yyval.defoptlist) = MK3(defoptlist, (yyvsp[0].str), NULL, NULL); }
#line 2348 "gram.c"
    break;

  case 130: /* defopt: WORD '=' value  */
#line 664 "gram.y"
                                        { (yyval.defoptlist) = MK3(defoptlist, (yyvsp[-2].str), (yyvsp[0].str), NULL); }
#line 2354 "gram.c"
    break;

  case 131: /* defopt: WORD COLONEQ value  */
#line 665 "gram.y"
                                        { (yyval.defoptlist) = MK3(defoptlist, (yyvsp[-2].str), NULL, (yyvsp[0].str)); }
#line 2360 "gram.c"
    break;

  case 132: /* defopt: WORD '=' value COLONEQ value  */
#line 666 "gram.y"
                                        { (yyval.defoptlist) = MK3(defoptlist, (yyvsp[-4].str), (yyvsp[-2].str), (yyvsp[0].str)); }
#line 2366 "gram.c"
    break;

  case 135: /* condmkoption: condexpr mkvarname PLUSEQ value  */
#line 677 "gram.y"
                                        { appendcondmkoption((yyvsp[-3].condexpr), (yyvsp[-2].str), (yyvsp[0].str)); }
#line 2372 "gram.c"
    break;

  case 136: /* devbase: WORD  */
#line 682 "gram.y"
                                        { (yyval.devb) = getdevbase((yyvsp[0].str)); }
#line 2378 "gram.c"
    break;

  case 137: /* devattach_opt: %empty  */
#line 687 "gram.y"
                                        { (yyval.deva) = NULL; }
#line 2384 "gram.c"
    break;

  case 138: /* devattach_opt: WITH WORD  */
#line 688 "gram.y"
                                        { (yyval.deva) = getdevattach((yyvsp[0].str)); }
#line 2390 "gram.c"
    break;

  case 141: /* majordef: devbase '=' int32  */
#line 700 "gram.y"
                                        { setmajor((yyvsp[-2].devb), (yyvsp[0].i32)); }
#line 2396 "gram.c"
    break;

  case 142: /* int32: NUMBER  */
#line 704 "gram.y"
                {
		if ((yyvsp[0].num).val > INT_MAX || (yyvsp[0].num).val < INT_MIN)
			cfgerror("overflow %" PRId64, (yyvsp[0].num).val);
		else
			(yyval.i32) = (int32_t)(yyvsp[0].num).val;
	}
#line 2407 "gram.c"
    break;

  case 146: /* selections: selections selection '\n'  */
#line 727 "gram.y"
                                        { wrap_continue(); }
#line 2413 "gram.c"
    break;

  case 147: /* selections: selections error '\n'  */
#line 728 "gram.y"
                                        { wrap_cleanup(); }
#line 2419 "gram.c"
    break;

  case 169: /* select_attr: SELECT WORD  */
#line 757 "gram.y"
                                        { addattr((yyvsp[0].str)); }
#line 2425 "gram.c"
    break;

  case 170: /* select_no_attr: no SELECT WORD  */
#line 761 "gram.y"
                                        { delattr((yyvsp[0].str), (yyvsp[-2].i32)); }
#line 2431 "gram.c"
    break;

  case 171: /* $@1: %empty  */
#line 765 "gram.y"
                       { nowarn = (yyvsp[-1].i32); }
#line 2437 "gram.c"
    break;

  case 172: /* select_no_filesystems: no FILE_SYSTEM $@1 no_fs_list  */
#line 765 "gram.y"
                                                   { nowarn = 0; }
#line 2443 "gram.c"
    break;

  case 174: /* $@2: %empty  */
#line 773 "gram.y"
                       { nowarn = (yyvsp[-1].i32); }
#line 2449 "gram.c"
    break;

  case 175: /* select_no_makeoptions: no MAKEOPTIONS $@2 no_mkopt_list  */
#line 773 "gram.y"
                                                      { nowarn = 0; }
#line 2455 "gram.c"
    break;

  case 177: /* $@3: %empty  */
#line 781 "gram.y"
                   { nowarn = (yyvsp[-1].i32); }
#line 2461 "gram.c"
    break;

  case 178: /* select_no_options: no OPTIONS $@3 no_opt_list  */
#line 781 "gram.y"
                                                { nowarn = 0; }
#line 2467 "gram.c"
    break;

  case 180: /* select_maxusers: MAXUSERS int32  */
#line 789 "gram.y"
                                        { setmaxusers((yyvsp[0].i32)); }
#line 2473 "gram.c"
    break;

  case 181: /* select_ident: IDENT stringvalue  */
#line 793 "gram.y"
                                        { setident((yyvsp[0].str)); }
#line 2479 "gram.c"
    break;

  case 182: /* select_no_ident: no IDENT  */
#line 797 "gram.y"
                                        { setident(NULL); }
#line 2485 "gram.c"
    break;

  case 183: /* select_config: CONFIG conf root_spec sysparam_list  */
#line 802 "gram.y"
                                        { addconf(&conf); }
#line 2491 "gram.c"
    break;

  case 184: /* select_no_config: no CONFIG WORD  */
#line 806 "gram.y"
                                        { delconf((yyvsp[0].str), (yyvsp[-2].i32)); }
#line 2497 "gram.c"
    break;

  case 185: /* select_no_pseudodev: no PSEUDO_DEVICE WORD  */
#line 810 "gram.y"
                                        { delpseudo((yyvsp[0].str), (yyvsp[-2].i32)); }
#line 2503 "gram.c"
    break;

  case 186: /* select_pseudodev: PSEUDO_DEVICE WORD npseudo  */
#line 814 "gram.y"
                                        { addpseudo((yyvsp[-1].str), (yyvsp[0].i32)); }
#line 2509 "gram.c"
    break;

  case 187: /* select_pseudoroot: PSEUDO_ROOT device_instance  */
#line 818 "gram.y"
                                        { addpseudoroot((yyvsp[0].str)); }
#line 2515 "gram.c"
    break;

  case 188: /* select_no_device_instance_attachment: no device_instance AT attachment  */
#line 823 "gram.y"
                                        { deldevi((yyvsp[-2].str), (yyvsp[0].str), (yyvsp[-3].i32)); }
#line 2521 "gram.c"
    break;

  case 189: /* select_no_device_attachment: no DEVICE AT attachment  */
#line 827 "gram.y"
                                        { deldeva((yyvsp[0].str), (yyvsp[-3].i32)); }
#line 2527 "gram.c"
    break;

  case 190: /* select_no_device_instance: no device_instance  */
#line 831 "gram.y"
                                        { deldev((yyvsp[0].str), (yyvsp[-1].i32)); }
#line 2533 "gram.c"
    break;

  case 191: /* select_device_instance: device_instance AT attachment locators device_flags  */
#line 836 "gram.y"
                                        { adddev((yyvsp[-4].str), (yyvsp[-2].str), (yyvsp[-1].loclist), (yyvsp[0].i32)); }
#line 2539 "gram.c"
    break;

  case 194: /* fsoption: WORD  */
#line 847 "gram.y"
                                        { addfsoption((yyvsp[0].str)); }
#line 2545 "gram.c"
    break;

  case 197: /* no_fsoption: WORD  */
#line 858 "gram.y"
                                        { delfsoption((yyvsp[0].str), nowarn); }
#line 2551 "gram.c"
    break;

  case 200: /* mkoption: mkvarname '=' value  */
#line 870 "gram.y"
                                        { addmkoption((yyvsp[-2].str), (yyvsp[0].str)); }
#line 2557 "gram.c"
    break;

  case 201: /* mkoption: mkvarname PLUSEQ value  */
#line 871 "gram.y"
                                        { appendmkoption((yyvsp[-2].str), (yyvsp[0].str)); }
#line 2563 "gram.c"
    break;

  case 204: /* no_mkoption: WORD  */
#line 883 "gram.y"
                                        { delmkoption((yyvsp[0].str), nowarn); }
#line 2569 "gram.c"
    break;

  case 207: /* option: WORD  */
#line 894 "gram.y"
                                        { addoption((yyvsp[0].str), NULL); }
#line 2575 "gram.c"
    break;

  case 208: /* option: WORD '=' value  */
#line 895 "gram.y"
                                        { addoption((yyvsp[-2].str), (yyvsp[0].str)); }
#line 2581 "gram.c"
    break;

  case 211: /* no_option: WORD  */
#line 906 "gram.y"
                                        { deloption((yyvsp[0].str), nowarn); }
#line 2587 "gram.c"
    break;

  case 212: /* conf: WORD  */
#line 911 "gram.y"
                                        {
		conf.cf_name = (yyvsp[0].str);
		conf.cf_where.w_srcline = currentline();
		conf.cf_fstype = NULL;
		conf.cf_root = NULL;
		conf.cf_dump = NULL;
	}
#line 2599 "gram.c"
    break;

  case 213: /* root_spec: ROOT on_opt dev_spec  */
#line 922 "gram.y"
                                        { setconf(&conf.cf_root, "root", (yyvsp[0].list)); }
#line 2605 "gram.c"
    break;

  case 214: /* root_spec: ROOT on_opt dev_spec fs_spec  */
#line 923 "gram.y"
                                        { setconf(&conf.cf_root, "root", (yyvsp[-1].list)); }
#line 2611 "gram.c"
    break;

  case 215: /* dev_spec: '?'  */
#line 928 "gram.y"
                                        { (yyval.list) = new_spi(intern("?"),
					    NULL,
					    (long long)NODEV); }
#line 2619 "gram.c"
    break;

  case 216: /* dev_spec: QSTRING  */
#line 931 "gram.y"
                                        { (yyval.list) = new_spi((yyvsp[0].str),
					    __UNCONST("spec"),
					    (long long)NODEV); }
#line 2627 "gram.c"
    break;

  case 217: /* dev_spec: WORD  */
#line 934 "gram.y"
                                        { (yyval.list) = new_spi((yyvsp[0].str),
					    NULL,
					    (long long)NODEV); }
#line 2635 "gram.c"
    break;

  case 218: /* dev_spec: major_minor  */
#line 937 "gram.y"
                                        { (yyval.list) = new_si(NULL, (yyvsp[0].val)); }
#line 2641 "gram.c"
    break;

  case 219: /* major_minor: MAJOR NUMBER MINOR NUMBER  */
#line 942 "gram.y"
                                        { (yyval.val) = (int64_t)makedev((yyvsp[-2].num).val, (yyvsp[0].num).val); }
#line 2647 "gram.c"
    break;

  case 220: /* fs_spec: TYPE '?'  */
#line 947 "gram.y"
                                   { setfstype(&conf.cf_fstype, intern("?")); }
#line 2653 "gram.c"
    break;

  case 221: /* fs_spec: TYPE QSTRING  */
#line 948 "gram.y"
                                        { setfstype(&conf.cf_fstype, (yyvsp[0].str)); }
#line 2659 "gram.c"
    break;

  case 222: /* fs_spec: TYPE WORD  */
#line 949 "gram.y"
                                        { setfstype(&conf.cf_fstype, (yyvsp[0].str)); }
#line 2665 "gram.c"
    break;

  case 225: /* sysparam: DUMPS on_opt dev_spec  */
#line 960 "gram.y"
                                       { setconf(&conf.cf_dump, "dumps", (yyvsp[0].list)); }
#line 2671 "gram.c"
    break;

  case 226: /* npseudo: %empty  */
#line 965 "gram.y"
                                        { (yyval.i32) = 1; }
#line 2677 "gram.c"
    break;

  case 227: /* npseudo: int32  */
#line 966 "gram.y"
                                        { (yyval.i32) = (yyvsp[0].i32); }
#line 2683 "gram.c"
    break;

  case 228: /* device_instance: WORD  */
#line 971 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2689 "gram.c"
    break;

  case 229: /* device_instance: WORD '*'  */
#line 972 "gram.y"
                                        { (yyval.str) = starref((yyvsp[-1].str)); }
#line 2695 "gram.c"
    break;

  case 230: /* attachment: ROOT  */
#line 977 "gram.y"
                                        { (yyval.str) = NULL; }
#line 2701 "gram.c"
    break;

  case 231: /* attachment: WORD  */
#line 978 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2707 "gram.c"
    break;

  case 232: /* attachment: WORD '?'  */
#line 979 "gram.y"
                                        { (yyval.str) = wildref((yyvsp[-1].str)); }
#line 2713 "gram.c"
    break;

  case 233: /* locators: %empty  */
#line 984 "gram.y"
                                        { (yyval.loclist) = NULL; }
#line 2719 "gram.c"
    break;

  case 234: /* locators: locators locator  */
#line 985 "gram.y"
                                        { (yyval.loclist) = (yyvsp[0].loclist); app((yyvsp[0].loclist), (yyvsp[-1].loclist)); }
#line 2725 "gram.c"
    break;

  case 235: /* locator: WORD '?'  */
#line 990 "gram.y"
                                        { (yyval.loclist) = MK3(loc, (yyvsp[-1].str), NULL, 0); }
#line 2731 "gram.c"
    break;

  case 236: /* locator: WORD values  */
#line 991 "gram.y"
                                        { (yyval.loclist) = namelocvals((yyvsp[-1].str), (yyvsp[0].loclist)); }
#line 2737 "gram.c"
    break;

  case 237: /* device_flags: %empty  */
#line 996 "gram.y"
                                        { (yyval.i32) = 0; }
#line 2743 "gram.c"
    break;

  case 238: /* device_flags: FLAGS int32  */
#line 997 "gram.y"
                                        { (yyval.i32) = (yyvsp[0].i32); }
#line 2749 "gram.c"
    break;

  case 241: /* cond_or_expr: cond_or_expr '|' cond_and_expr  */
#line 1020 "gram.y"
                                                { (yyval.condexpr) = MKF2(cx, or, (yyvsp[-2].condexpr), (yyvsp[0].condexpr)); }
#line 2755 "gram.c"
    break;

  case 243: /* cond_and_expr: cond_and_expr '&' cond_prefix_expr  */
#line 1025 "gram.y"
                                                { (yyval.condexpr) = MKF2(cx, and, (yyvsp[-2].condexpr), (yyvsp[0].condexpr)); }
#line 2761 "gram.c"
    break;

  case 245: /* cond_base_expr: condatom  */
#line 1035 "gram.y"
                                        { (yyval.condexpr) = (yyvsp[0].condexpr); }
#line 2767 "gram.c"
    break;

  case 246: /* cond_base_expr: '!' condatom  */
#line 1036 "gram.y"
                                        { (yyval.condexpr) = MKF1(cx, not, (yyvsp[0].condexpr)); }
#line 2773 "gram.c"
    break;

  case 247: /* cond_base_expr: '(' condexpr ')'  */
#line 1037 "gram.y"
                                        { (yyval.condexpr) = (yyvsp[-1].condexpr); }
#line 2779 "gram.c"
    break;

  case 248: /* condatom: WORD  */
#line 1042 "gram.y"
                                        { (yyval.condexpr) = MKF1(cx, atom, (yyvsp[0].str)); }
#line 2785 "gram.c"
    break;

  case 249: /* mkvarname: QSTRING  */
#line 1053 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2791 "gram.c"
    break;

  case 250: /* mkvarname: WORD  */
#line 1054 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2797 "gram.c"
    break;

  case 251: /* optfile_opt: %empty  */
#line 1059 "gram.y"
                                        { (yyval.str) = NULL; }
#line 2803 "gram.c"
    break;

  case 252: /* optfile_opt: filename  */
#line 1060 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2809 "gram.c"
    break;

  case 253: /* filename: QSTRING  */
#line 1065 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2815 "gram.c"
    break;

  case 254: /* filename: PATHNAME  */
#line 1066 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2821 "gram.c"
    break;

  case 255: /* value: QSTRING  */
#line 1071 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2827 "gram.c"
    break;

  case 256: /* value: WORD  */
#line 1072 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2833 "gram.c"
    break;

  case 257: /* value: EMPTYSTRING  */
#line 1073 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2839 "gram.c"
    break;

  case 258: /* value: signed_number  */
#line 1074 "gram.y"
                                        {
		char bf[40];

		(void)snprintf(bf, sizeof(bf), FORMAT((yyvsp[0].num)), (long long)(yyvsp[0].num).val);
		(yyval.str) = intern(bf);
	  }
#line 2850 "gram.c"
    break;

  case 259: /* stringvalue: QSTRING  */
#line 1084 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2856 "gram.c"
    break;

  case 260: /* stringvalue: WORD  */
#line 1085 "gram.y"
                                        { (yyval.str) = (yyvsp[0].str); }
#line 2862 "gram.c"
    break;

  case 261: /* values: value  */
#line 1091 "gram.y"
                                        { (yyval.loclist) = MKF2(loc, val, (yyvsp[0].str), NULL); }
#line 2868 "gram.c"
    break;

  case 262: /* values: value ',' values  */
#line 1092 "gram.y"
                                        { (yyval.loclist) = MKF2(loc, val, (yyvsp[-2].str), (yyvsp[0].loclist)); }
#line 2874 "gram.c"
    break;

  case 263: /* signed_number: NUMBER  */
#line 1097 "gram.y"
                                        { (yyval.num) = (yyvsp[0].num); }
#line 2880 "gram.c"
    break;

  case 264: /* signed_number: '-' NUMBER  */
#line 1098 "gram.y"
                                        { (yyval.num).fmt = (yyvsp[0].num).fmt; (yyval.num).val = -(yyvsp[0].num).val; }
#line 2886 "gram.c"
    break;


#line 2890 "gram.c"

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
      yyerror (YY_("syntax error"));
    }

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
                      yytoken, &yylval);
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


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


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
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 1107 "gram.y"


void
yyerror(const char *s)
{

	cfgerror("%s", s);
}

/************************************************************/

/*
 * Wrap allocations that live on the parser stack so that we can free
 * them again on error instead of leaking.
 */

#define MAX_WRAP 1000

struct wrap_entry {
	void *ptr;
	unsigned typecode;
};

static struct wrap_entry wrapstack[MAX_WRAP];
static unsigned wrap_depth;

/*
 * Remember pointer PTR with type-code CODE.
 */
static void
wrap_alloc(void *ptr, unsigned code)
{
	unsigned pos;

	if (wrap_depth >= MAX_WRAP) {
		panic("allocation wrapper stack overflow");
	}
	pos = wrap_depth++;
	wrapstack[pos].ptr = ptr;
	wrapstack[pos].typecode = code;
}

/*
 * We succeeded; commit to keeping everything that's been allocated so
 * far and clear the stack.
 */
static void
wrap_continue(void)
{
	wrap_depth = 0;
}

/*
 * We failed; destroy all the objects allocated.
 */
static void
wrap_cleanup(void)
{
	unsigned i;

	/*
	 * Destroy each item. Note that because everything allocated
	 * is entered on the list separately, lists and trees need to
	 * have their links blanked before being destroyed. Also note
	 * that strings are interned elsewhere and not handled by this
	 * mechanism.
	 */

	for (i=0; i<wrap_depth; i++) {
		switch (wrapstack[i].typecode) {
		    case WRAP_CODE_nvlist:
			nvfree(wrapstack[i].ptr);
			break;
		    case WRAP_CODE_defoptlist:
			{
				struct defoptlist *dl = wrapstack[i].ptr;

				dl->dl_next = NULL;
				defoptlist_destroy(dl);
			}
			break;
		    case WRAP_CODE_loclist:
			{
				struct loclist *ll = wrapstack[i].ptr;

				ll->ll_next = NULL;
				loclist_destroy(ll);
			}
			break;
		    case WRAP_CODE_attrlist:
			{
				struct attrlist *al = wrapstack[i].ptr;

				al->al_next = NULL;
				al->al_this = NULL;
				attrlist_destroy(al);
			}
			break;
		    case WRAP_CODE_condexpr:
			{
				struct condexpr *cx = wrapstack[i].ptr;

				cx->cx_type = CX_ATOM;
				cx->cx_atom = NULL;
				condexpr_destroy(cx);
			}
			break;
		    default:
			panic("invalid code %u on allocation wrapper stack",
			      wrapstack[i].typecode);
		}
	}

	wrap_depth = 0;
}

/*
 * Instantiate the wrapper functions.
 *
 * Each one calls wrap_alloc to save the pointer and then returns the
 * pointer again; these need to be generated with the preprocessor in
 * order to be typesafe.
 */
#define DEF_ALLOCWRAP(t) \
	static struct t *				\
	wrap_mk_##t(struct t *arg)			\
	{						\
		wrap_alloc(arg, WRAP_CODE_##t);		\
		return arg;				\
	}

DEF_ALLOCWRAP(nvlist);
DEF_ALLOCWRAP(defoptlist);
DEF_ALLOCWRAP(loclist);
DEF_ALLOCWRAP(attrlist);
DEF_ALLOCWRAP(condexpr);

/************************************************************/

/*
 * Data constructors
 *
 * (These are *beneath* the allocation wrappers.)
 */

static struct defoptlist *
mk_defoptlist(const char *name, const char *val, const char *lintval)
{
	return defoptlist_create(name, val, lintval);
}

static struct loclist *
mk_loc(const char *name, const char *str, long long num)
{
	return loclist_create(name, str, num);
}

static struct loclist *
mk_loc_val(const char *str, struct loclist *next)
{
	struct loclist *ll;

	ll = mk_loc(NULL, str, 0);
	ll->ll_next = next;
	return ll;
}

static struct attrlist *
mk_attrlist(struct attrlist *next, struct attr *a)
{
	return attrlist_cons(next, a);
}

static struct condexpr *
mk_cx_atom(const char *s)
{
	struct condexpr *cx;

	cx = condexpr_create(CX_ATOM);
	cx->cx_atom = s;
	return cx;
}

static struct condexpr *
mk_cx_not(struct condexpr *sub)
{
	struct condexpr *cx;

	cx = condexpr_create(CX_NOT);
	cx->cx_not = sub;
	return cx;
}

static struct condexpr *
mk_cx_and(struct condexpr *left, struct condexpr *right)
{
	struct condexpr *cx;

	cx = condexpr_create(CX_AND);
	cx->cx_and.left = left;
	cx->cx_and.right = right;
	return cx;
}

static struct condexpr *
mk_cx_or(struct condexpr *left, struct condexpr *right)
{
	struct condexpr *cx;

	cx = condexpr_create(CX_OR);
	cx->cx_or.left = left;
	cx->cx_or.right = right;
	return cx;
}

/************************************************************/

static void
setmachine(const char *mch, const char *mcharch, struct nvlist *mchsubarches,
	int isioconf)
{
	char buf[MAXPATHLEN];
	struct nvlist *nv;

	if (isioconf) {
		if (include(_PATH_DEVNULL, ENDDEFS, 0, 0) != 0)
			exit(1);
		ioconfname = mch;
		return;
	}

	machine = mch;
	machinearch = mcharch;
	machinesubarches = mchsubarches;

	/*
	 * Define attributes for all the given names
	 */
	if (defattr(machine, NULL, NULL, 0) != 0 ||
	    (machinearch != NULL &&
	     defattr(machinearch, NULL, NULL, 0) != 0))
		exit(1);
	for (nv = machinesubarches; nv != NULL; nv = nv->nv_next) {
		if (defattr(nv->nv_name, NULL, NULL, 0) != 0)
			exit(1);
	}

	/*
	 * Set up the file inclusion stack.  This empty include tells
	 * the parser there are no more device definitions coming.
	 */
	if (include(_PATH_DEVNULL, ENDDEFS, 0, 0) != 0)
		exit(1);

	/* Include arch/${MACHINE}/conf/files.${MACHINE} */
	(void)snprintf(buf, sizeof(buf), "arch/%s/conf/files.%s",
	    machine, machine);
	if (include(buf, ENDFILE, 0, 0) != 0)
		exit(1);

	/* Include any arch/${MACHINE_SUBARCH}/conf/files.${MACHINE_SUBARCH} */
	for (nv = machinesubarches; nv != NULL; nv = nv->nv_next) {
		(void)snprintf(buf, sizeof(buf), "arch/%s/conf/files.%s",
		    nv->nv_name, nv->nv_name);
		if (include(buf, ENDFILE, 0, 0) != 0)
			exit(1);
	}

	/* Include any arch/${MACHINE_ARCH}/conf/files.${MACHINE_ARCH} */
	if (machinearch != NULL)
		(void)snprintf(buf, sizeof(buf), "arch/%s/conf/files.%s",
		    machinearch, machinearch);
	else
		strlcpy(buf, _PATH_DEVNULL, sizeof(buf));
	if (include(buf, ENDFILE, 0, 0) != 0)
		exit(1);

	/*
	 * Include the global conf/files.  As the last thing
	 * pushed on the stack, it will be processed first.
	 */
	if (include("conf/files", ENDFILE, 0, 0) != 0)
		exit(1);

	oktopackage = 1;
}

static void
check_maxpart(void)
{

	if (maxpartitions <= 0 && ioconfname == NULL) {
		stop("cannot proceed without maxpartitions specifier");
	}
}

static void
check_version(void)
{
	/*
	 * In essence, version is 0 and is not supported anymore
	 */
	if (version < CONFIG_MINVERSION)
		stop("your sources are out of date -- please update.");
}

/*
 * Prepend a blank entry to the locator definitions so the code in
 * sem.c can distinguish "empty locator list" from "no locator list".
 * XXX gross.
 */
static struct loclist *
present_loclist(struct loclist *ll)
{
	struct loclist *ret;

	ret = MK3(loc, "", NULL, 0);
	ret->ll_next = ll;
	return ret;
}

static void
app(struct loclist *p, struct loclist *q)
{
	while (p->ll_next)
		p = p->ll_next;
	p->ll_next = q;
}

static struct loclist *
locarray(const char *name, int count, struct loclist *adefs, int opt)
{
	struct loclist *defs = adefs;
	struct loclist **p;
	char buf[200];
	int i;

	if (count <= 0) {
		fprintf(stderr, "config: array with <= 0 size: %s\n", name);
		exit(1);
	}
	p = &defs;
	for(i = 0; i < count; i++) {
		if (*p == NULL)
			*p = MK3(loc, NULL, "0", 0);
		snprintf(buf, sizeof(buf), "%s%c%d", name, ARRCHR, i);
		(*p)->ll_name = i == 0 ? name : intern(buf);
		(*p)->ll_num = i > 0 || opt;
		p = &(*p)->ll_next;
	}
	*p = 0;
	return defs;
}


static struct loclist *
namelocvals(const char *name, struct loclist *vals)
{
	struct loclist *p;
	char buf[200];
	int i;

	for (i = 0, p = vals; p; i++, p = p->ll_next) {
		snprintf(buf, sizeof(buf), "%s%c%d", name, ARRCHR, i);
		p->ll_name = i == 0 ? name : intern(buf);
	}
	return vals;
}
