/*                        -*- C++ -*-
 * Copyright (C) 2026 Felix Salfelder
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
 * Verilog-AMS vcddump etc.
 */
/*--------------------------------------------------------------------------*/
#include "mg_func.h"
#include "mg_.h"
#include "mg_out.cc"
#include "mg_token.h"
#include <globals.h>
#include <u_parameter.h>
/*--------------------------------------------------------------------------*/
namespace{
/*--------------------------------------------------------------------------*/
class DUMPFILE : public MGVAMS_TASK {
public:
  explicit DUMPFILE() : MGVAMS_TASK(){ set_label("$dumpfile"); }
  DUMPFILE* clone()const override { return new DUMPFILE(*this); }
private:
  std::string eval(CS&, const PARAM_LIST*)const override{ untested();
    return "$$dumpfile";
  }
  bool is_common()const override {untested(); return true;}
  bool is_in_common()const override { return false;} // BUG?
  bool has_modes()const override { return true;}
  bool has_state()const override {untested(); return false;}
  bool needs_context()const override { return true;} // has accept?
  bool has_tr_review()const override {return true;}
  bool has_tr_advance()const override {return true;}
  bool has_tr_accept()const override {return true;}
  bool has_tr_begin()const override {return true;}
  bool static_code()const override {return false;}
  // Token* new_token(Module&, size_t)const override{ return nullptr; }
  std::ostream& args(std::ostream& o, bool names=false)const {
    o << "string";
    if(names){
      o << " s";
    }else{
    }
    return o;
  }
  void voidargs(std::ostream& o)const {
    for(size_t i=1; i<num_args(); ++i) {
      o << " (void) a" << i << ";\n";
    }
  }
public: // DUMPFILE overrides
  void make_cc_dev(std::ostream& o)const override {
    o__ "class cls" << label() << "{\n";
    o____ "COMPONENT* _dumper{nullptr};\n";
    o____ "bool _pushed{false};\n"; // HACK

    o__ "public:\n";
    o____ "cls" << label() << "() {\n";
    o______ "auto proto = device_dispatcher[\"__vcddump\"];\n";
    o______ "if(proto) {\n";
    o________ "_dumper = prechecked_cast<COMPONENT*>(proto->clone_instance());\n";
    o________ "assert(_dumper);\n";
    o______ "}else{\n";
    o______ "}\n";
    o____ "}\n";
    o____ "~cls" << label() << "() {if(!_pushed) delete (CARD*)_dumper;}\n";
    o____ "void tr_eval(CARD*, string const&)const {}\n";
    o____ "void tr_begin(MOD*, string const&)const {}\n";

    o____ "void tr_initial(MOD* d, string const& s) {\n";
    o______ "if(_dumper) {\n";
    o________ "_dumper->set_owner(d);\n";
    o________ "d->subckt()->push_back(_dumper);\n";
    o________ "_pushed = true;\n";
    o______ "}else{\n";
    o________  "incomplete();\n";
    o______ "}\n";
    o______ "trace1(\"write::tr_begin\", _sim->_time0);\n";
    o______ "if(_dumper) {\n";
    o________ "std::string s_(\"\\\"\" + s + \"\\\"\");\n";
    o________ "_dumper->set_param_by_index(0, s_, 1);\n";
    //o________ "_dumper->tr_begin();\n";
    o______ "}else{\n";
    o______ "}\n";
    o____ "}\n";

    o____ "void set(node_t& n){\n";
    o______ "if(_dumper) {\n";
    o________ "int i = _dumper->int_nodes();\n";
    o__________ "std::string s;\n";
    o______ "_dumper->set_param_by_index(999, s, i);\n";
    o______ "_dumper->n_(i) = n.operator->();\n";
    o______ "_dumper->set_param_by_index(1000, s, i);\n";
    o______ "}\n";
    o____ "}\n";

    o____ "void finish(MOD*, "; args(o) << ")const {}\n";
    o____ "void tr_review(MOD* d, "; args(o) << ") {}\n";
    o____ "void tr_advance(MOD* d, "; args(o) << ") { untested();\n";
    o______ "if(_dumper) {untested();\n";
    o________ "assert(d); _dumper->tr_advance();\n";
    o______ "}else{\n";
    o______ "}\n";
    o____ "}\n";

    o____ "void tr_regress(CARD*, "; args(o) << ") {}\n";
    o____ "void tr_accept(CARD*, string const&)const {\n";
    o______ "if(_dumper) {\n";
    o________ "// _dumper->tr_accept();\n";
    o______ "}else{\n";
    o______ "}\n";
    o____ "}\n";

    o____ "void precalc(CARD const*, "; args(o) << ")const { /*nop*/ }\n";
    o____ "void af(CARD const*, "; args(o); o << ")const { incomplete(); /* BUG */ }\n";
    o__ "}_" << label() << ";\n";
  }
  std::string code_name()const override{
    return "_" + label() + ".";
  }
} write;
DISPATCHER<FUNCTION>::INSTALL d_write(&function_dispatcher, "$dumpfile", &write);
/*--------------------------------------------------------------------------*/
class DUMPVARS : public MGVAMS_TASK {
public:
  explicit DUMPVARS() : MGVAMS_TASK(){ set_label("$dumpvars"); }
  DUMPVARS* clone()const override { return new DUMPVARS(*this); }
private:
  std::string eval(CS&, const PARAM_LIST*)const override{ untested();
    return "$$dumpvars";
  }
  bool is_common()const override {untested(); return true;}
  bool is_in_common()const override { return false;} // BUG?
  bool has_modes()const override { return true;}
  bool has_state()const override {untested(); return false;}
  bool needs_context()const override { return true;} // has accept?
  bool has_tr_review()const override {return true;}
  bool has_tr_advance()const override {return true;}
  bool has_tr_regress()const override { untested();return false;}
  bool has_tr_accept()const override {return true;}
  bool has_tr_begin()const override {return true;}
  bool has_tr_restore()const override {return false;}
  bool static_code()const override {return false;}
  // Token* new_token(Module&, size_t)const override{ return nullptr; }
  std::ostream& args(std::ostream& o, bool names=false)const {
    o << "int";
    if(names){
      o << " recurse";
    }else{
    }
    for(int i=1; i<int(num_args()); ++i) {
      // o____  ", va::LNR const&";
      o____  ", node_t&";
      if(names){
       o << " n" << i;
      }else{
      }
    }
    return o;
  }
  void voidargs(std::ostream& o)const {
    for(int i=1; i<int(num_args()); ++i) {
      o << " (void) n" << i << ";\n";
    }
  }
public: // DUMPVAR overrides
  void make_cc_dev(std::ostream& o)const override {
    o__ "struct cls" << label() << "{\n";
    o____ "void tr_eval(CARD* d, "; args(o, true) << ")const { (void)d; }\n";
    o____ "void tr_initial(MOD* d, "; args(o, true) << ")const {\n";
    for(int i=1; i < int(num_args()); ++i) {
      o______ "d->_t_$dumpfile0.set(n" << i << ");\n";
    }
    o____ "}\n";

    o____ "void finish(MOD*, "; args(o, false) << ")const {}\n";
    o____ "void tr_begin(MOD*, "; args(o, false) << ")const {}\n";
    o____ "void tr_review(MOD*, "; args(o) << ") {}\n";

    o____ "void tr_advance(MOD* d, "; args(o) << ") {\n";
    o______ "trace1(\"write::tr_advance\", _sim->_time0);\n";
    o______ "assert(d); d->q_accept();\n";
    o____"}\n";

    o____ "void tr_regress(CARD*, "; args(o) << ") {}\n";

    o____ "void tr_accept(CARD*, "; args(o, true) << ")const {\n";
    o____ "}\n";

    o____ "void precalc(CARD const*, "; args(o) << ")const { /*nop*/ }\n";
    o____ "void af(CARD const*, "; args(o); o << ")const { incomplete(); /* BUG */ }\n";
    o__ "}_" << label() << ";\n";
  }
  std::string code_name()const override{
    return "/*w*/_" + label() + ".";
  }
}t2;
DISPATCHER<FUNCTION>::INSTALL d2(&function_dispatcher, "$dumpvars", &t2);
/*--------------------------------------------------------------------------*/
class DUMPON : public MGVAMS_TASK {
  bool _on{true};
public:
  explicit DUMPON(bool on) : MGVAMS_TASK(), _on(on){
    if(on){
      set_label("$dumpon");
    }else{
      set_label("$dumpff");
    }
  }
  explicit DUMPON(DUMPON const&p) : MGVAMS_TASK(p), _on(p._on) {}
  DUMPON* clone()const override { incomplete(); return new DUMPON(*this); }
private:
  std::string eval(CS&, const PARAM_LIST*)const override{ untested();
    return "$" + short_label();
  }
};
DUMPON t3(true);
DISPATCHER<FUNCTION>::INSTALL d3(&function_dispatcher, "$dumpon", &t3);
DUMPON t4(false);
DISPATCHER<FUNCTION>::INSTALL d4(&function_dispatcher, "$dumpoff", &t4);
/*--------------------------------------------------------------------------*/
}
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
// vim:ts=8:sw=2:noet
