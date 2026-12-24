/*                        -*- C++ -*-
 * Copyright (C) 2023 Felix Salfelder
 * Author: Felix Salfelder
 *
 * This file is part of "Gnucap", the Gnu Circuit Analysis Package
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3, or (at your option)
 * any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA
 * 02110-1301, USA.
 *------------------------------------------------------------------
 * Verilog-AMS filters: "slew". This is a stub, proof-of-concept
 */
/*--------------------------------------------------------------------------*/
#include "mg_func.h"
#include "mg_filter.h" // BUG?
#include "mg_out.h"
#include "mg_token.h"
#include <globals.h>
#include <u_parameter.h>
#include "mg_.h" // BUG
#include "f__.cc"
/*--------------------------------------------------------------------------*/
namespace {
/*--------------------------------------------------------------------------*/
class SLEW : public MGVAMS_FILTER {
//  Module* _m{nullptr};
 // Filter const* _f{nullptr};
public:
  explicit SLEW() : MGVAMS_FILTER() {
    set_label("slew");
  }
  SLEW* clone()const override {
    return new SLEW(*this);
  }
  std::string code_name()const override {
    return "_b_" + short_label();
  }
  bool has_tr_advance()const override {return true;}
  int max_args()const override { return 3;}
  bool port_hack()const override {return false;}
  bool is_analog_filter()const override {return true;}

  Node_Ref p()const override { untested(); return _br->p(); }
  Node_Ref n()const override { untested(); return _br->n(); }
private:
  int num_values()const override {return int(num_args());}
  void make_cc_dev(std::ostream& o)const override{
    std::string cn = _br->code_name();

//    o__ "ELEMENT* _f" << label() << "{nullptr};\n";
    make_cc_dev_(o);
    o__ "bool _short"+code_name()+"()const {return " << bool(_output) << ";}\n";
    o__ "ddouble " << code_name() << "__precalc(";
      std::string comma;
      for(size_t n=0; n<num_args(); ++n){
	o << comma << "ddouble";
	comma = ", ";
      }
    o << "){\n";
    o____ "return 0.;\n";
    o__ "}\n";
  }
  Branch const* output()const override;
  void make_assign(std::ostream& o)const {
    // assert(_f);
    assert(_br);
    char sign = '+';
    assert(_br);
    std::string cn = _br->code_name();
    o__ "auto ar = d->_st" << cn << ".args(); // state;\n";
    o__ "auto st = d->_st" << cn << ".ptr(); // state;\n";
    if(num_args() > 1){
      o__ "ar[1] = t1; // max_pos\n";
    }else{
    }
    if(num_args() > 2){
      o__ "ar[2] = t2; // max_neg\n";
    }else{
    }
    o__ "ar[0] = " << sign << " " << "t0.value();\n";
    o__ "assert(d->" << cn << ");\n";
    o__ "d->" << cn << "->do_tr();\n";
    o__ "t0.set_value(st[0]);\n";
    o__ "t0.chain(st[1]);\n"; // BUG.
    o__ "trace4(\"slew ar\", ar[0], ar[1], ar[2], st[0]);\n";

      if(_br->is_short()){
	// output sent to other branch
      }else{
	o____ "t0[d_potential" << cn << "] = 1.;\n";
      }

    o__ "assert(t0 == t0);\n";
    o__ "return t0;\n";
  }
  void make_cc_common(std::ostream&)const override{}
  void make_cc_dev_(std::ostream& o)const{
    o__ " /*dev*/ ddouble " << code_name() << "(";
      std::string comma;
      for(size_t n=0; n<num_args(); ++n){
	o << comma << "ddouble t" << n;
	comma = ", ";
      }
    o << ");\n";
  }
  void make_cc_impl(std::ostream&o)const override{
    assert(_m); // owner?
   // assert(_f);
    std::string id = _m->identifier().to_string();
    o << "MOD_" << id << "::ddouble";
    o << " MOD_" << id << "::" << code_name() << "(";
    std::string comma;
    for(size_t n=0; n<num_args(); ++n){
      o << comma << "ddouble t" << n;
      comma = ", ";
    }
    o << ")\n{\n";
    o__ "MOD_" << id << "* d = prechecked_cast<MOD_" << id << "*>(this);\n";
    o__ "assert(d);\n";
    make_assign(o);
    o << "}\n"
      "/*--------------------------------------"
      "------------------------------------*/\n";
  }
public: // HACK
  Branch* branch()const override { return _br; }
} slew;
DISPATCHER<FUNCTION>::INSTALL d_slew(&function_dispatcher, "slew", &slew);
/*--------------------------------------------------------------------------*/
}
/*--------------------------------------------------------------------------*/
Branch const* SLEW::output() const
{
  if(_output){
    return _output;
  }else{
    return _br;
  }
}
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
// vim:ts=8:sw=2:noet
