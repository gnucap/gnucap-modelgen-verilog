/*                              -*- C++ -*-
 * Copyright (C) 2026 Felix Salfelder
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
 * dump vcd
 */
#include "e_logicmod.h"
#include "globals.h"
// #include "m_va.h"
#include "l_va.h"
#include "e_subckt.h"
#include "u_xprobe.h"
#include "e_logic.h"
#include "e_elemnt.h"
#include "e_logicnode__.h"
#include <fstream>
#include <iomanip>
/*--------------------------------------------------------------------------*/
namespace {
/*--------------------------------------------------------------------------*/
class DEV_VCDDUMP : public COMPONENT {
private:
  mutable node_t _nodes[17]; // TODO
  PARAMETER<String> _filename;
  std::ofstream _out;
  std::vector<std::string> _codes;
  std::vector<std::string> _references;
  std::vector<char> _change;
  double _prev{-1.};
  int _int_nodes{0};
public:
  explicit	DEV_VCDDUMP(COMMON_COMPONENT* c=nullptr) : COMPONENT(c) {}
  explicit	DEV_VCDDUMP() : COMPONENT() {}
  explicit	DEV_VCDDUMP(const DEV_VCDDUMP& p);
		~DEV_VCDDUMP();
private: // override virtuals
  char	   id_letter()const override	{ untested();return '\0';}
  std::string value_name()const override{ untested();return "";}
  bool	      print_type_in_spice()const override{ untested();return true;}
  std::string dev_type()const override {return "__vcddump";}
  int	   max_nodes()const override {return 17;}
  int	   min_nodes()const override {return 0;}
  int	   matrix_nodes()const override	{return net_nodes()+int_nodes();}
  int	   int_nodes()const override	{return _int_nodes;}
  int	   net_nodes()const override {return _net_nodes;}
  CARD*	   clone()const override {return new DEV_VCDDUMP(*this);}
  //void   precalc_first()override;
  void   expand_first()override;
  //void   expand()override;
  //void   map_nodes()override;
  void	   tr_iwant_matrix()override {}
  void	   ac_iwant_matrix()override {}
/*--------------------------------------------------------------------------*/
  void	   precalc_last() override;
  //void   map_nodes();

  void	   tr_begin()override;
  //void   tr_restore()override;
  void     dc_advance()override { q_accept();}
  void	   tr_advance_recursive()override;
  void	   tr_advance()override;
  void	   tr_regress()override;
  bool	   tr_needs_eval()const override {return false;}
  // void  tr_queue_eval()override;
  // bool  do_tr()override;
  // void  tr_load()override;
  // void  tr_unload()override;
  // TIME_PAIR tr_review()override;
  void	   tr_accept()override;
  void	   tr_final()override;

  node_t& n_(int i)const override {
    assert(_nodes); assert(i>=0); assert(i<17); return _nodes[i];
  }
  node_t const& cn_(int i)const { return n_(i); }
  std::string port_name(int i)const override {
    return "n" + std::to_string(i);
  }
private:
  void	   initial();
  void	   dump_signal_names();
public:
  int param_count()const override {return COMPONENT::param_count() + 1;}
  int set_param_by_name(std::string, std::string)override;
  void set_param_by_index(int, std::string&, int) override;
  void set_parameters(const std::string& Label, CARD* Parent,
		      COMMON_COMPONENT* Common, double Value,
		      int state_count, double state[],
		      int node_count, const node_t nodes[])override;
};
/*--------------------------------------------------------------------------*/
DEV_VCDDUMP::DEV_VCDDUMP(DEV_VCDDUMP const& p) : COMPONENT(p),
  _filename(p._filename)
{
  // _nodes.resize(p.net_nodes());
  for (int i = 0;  i < net_nodes();  ++i) {
    _nodes[i] = p._nodes[i];
  }
}
/*--------------------------------------------------------------------------*/
DEV_VCDDUMP::~DEV_VCDDUMP()
{
  if (_out.is_open()) {
    _out.close();
    if (_out.fail()) { untested();
      // error(bDANGER, long_label() + " failed to close\n");
    }else{
    }
  }else{
  }
}
/*--------------------------------------------------------------------------*/
int DEV_VCDDUMP::set_param_by_name(std::string Name, std::string Value)
{
  if(Name == "filename"){
    _filename = Value;
    return 0;
  }else{
    return 1 + COMPONENT::set_param_by_name(Name, Value);
  }
}
/*--------------------------------------------------------------------------*/
std::string identifier_code(size_t index)
{
  std::string code;
  do {
    code += static_cast<char>('!' + index % 94);
    if (index < 94) {
      break;
    }
    index = index / 94 - 1;
  } while (true);
  return code;
}
/*--------------------------------------------------------------------------*/
void DEV_VCDDUMP::set_param_by_index(int i, std::string& s, int j)
{
  if(i==0){
    _filename = s;
    String ss;
    PARAM_LIST pp;
    _filename.e_val(ss, &pp);
    trace2("DEV_VCDDUMP::set_param_by_index", _filename, s);
    if(j==1) initial();
  }else if(i==999){
    //incomplete();
//    _nodes.resize ..
    assert(j<17);
    assert(_int_nodes == j);
    ++_int_nodes;
  }else if(i==1000){
    if(_change.size()){
      error(bDANGER, "can't add more nodes to dump, too late\n");
    }else{
    }
    assert(_int_nodes == j+1);
    // incomplete();
    assert(j<17);
    n_(j).map();
#if 1
    if(n_(j)->subckt()) {
    }else{
      n_(j)->new_subckt();
    }
    n_(j)->subckt()->push_back(this);
#endif
    _codes.push_back(identifier_code(i));

  }else{
    COMPONENT::set_param_by_index(i, s, j);
  }
}
/*--------------------------------------------------------------------------*/
void DEV_VCDDUMP::set_parameters(const std::string& Label, CARD *Owner,
			       COMMON_COMPONENT *Common, double Value,
			       int num_states, double States[],
			       int node_count, const node_t Nodes[])
{ untested();
  (void)Common;
  (void)Value;
  (void)num_states;
  (void)States;
  (void)node_count;
  (void)Nodes;
  set_label(Label);
  set_owner(Owner);
  incomplete();
}
/*--------------------------------------------------------------------------*/
void DEV_VCDDUMP::expand_first()
{
  COMPONENT::expand_first();

  static NODE const* wire = node_dispatcher["wire"];
  for (int ii = 1;  ii < net_nodes();  ++ii) {
    _nodes[ii].set_type(wire);
    _nodes[ii].set_input();
  }
}
/*--------------------------------------------------------------------------*/
void DEV_VCDDUMP::precalc_last()
{
  CARD_LIST* scope;
  if(owner()){
    scope = owner()->subckt();
  }else{ untested();
    scope = &CARD_LIST::card_list;
  }
  assert(scope);
  String def(std::string("dumpdefault.vcd"));
  _filename.e_val(def, scope->params());
}
/*--------------------------------------------------------------------------*/
class TIMESCALE {
  int _mag{1};
  std::string _unit{"ns"};
  long double _seconds{1.e-9};
public:
  TIMESCALE(double dtmin);
  std::string const& unit()const {return _unit;}
  int magnitude()const {return _mag;}
};
/*--------------------------------------------------------------------------*/
TIMESCALE::TIMESCALE(double dtmin)
{
  static const struct {
    const char* name;
    double seconds;
  } units[] = {
    {"fs", 1.e-15},
    {"ps", 1.e-12},
    {"ns", 1.e-9},
    {"us", 1.e-6},
    {"ms", 1.e-3},
    {"s",  1.}
  };

  _seconds = dtmin;
  _mag = 0;
  for(int i = 0; i < 6; ++i) {
    _mag = int(std::round( dtmin / units[i].seconds));
    if(_mag < 1000){
      _unit = units[i].name;
      break;
    }else{
    }
  }
}
/*--------------------------------------------------------------------------*/
void DEV_VCDDUMP::tr_begin()
{
  trace1("DEV_VCDDUMP::tr_begin", _filename);
  COMPONENT::tr_begin();
  initial();
}
/*--------------------------------------------------------------------------*/
void DEV_VCDDUMP::initial()
{
  trace1("DEV_VCDDUMP::initial", _filename);
  String filename = _filename;
  std::string fn = filename;
  _out.open(fn.c_str(), std::ios::out | std::ios::binary | std::ios::trunc);
  if (_out.fail()) {
    error(bDANGER, long_label() + " failed to open " + fn + "\n");
  }else{
  }
  _out.imbue(std::locale::classic());



  std::time_t now = std::time(nullptr);
  const char* date = std::ctime(&now);
  std::string date_text = date ? date : "unknown";
  while (!date_text.empty()
      && (date_text[date_text.size() - 1] == '\n'
	|| date_text[date_text.size() - 1] == '\r')) {
    date_text.erase(date_text.size() - 1);
  }
  _out << "$date " << date_text << " $end\n";
  _out << "$version Gnucap " << simulatorVersion() << " $end\n";
  TIMESCALE t(_sim->_dtmin);
  _out << "$timescale " << t.magnitude() << " " << t.unit() << " $end\n";

  if (!_out) {
    throw Exception(std::string("failed writing ") + std::string(String(_filename)));
  }else{
  }
}
/*--------------------------------------------------------------------------*/
void DEV_VCDDUMP::dump_signal_names()
{
  _codes.clear();
  for (int i = 0; i < matrix_nodes(); ++i) {
    _codes.push_back(identifier_code(i));
  }
  // _change.resize(matrix_nodes());

  std::string ll;
  if(short_label().size()){
    ll = long_label();
  }else{
    assert(owner());
    ll = owner()->long_label();
  }
  _out << "$scope module " << ll << " $end\n";
  for (int i = 0; i < matrix_nodes(); ++i) {
    if(dynamic_cast<LOGIC_NODE_BASE const*>(((node_t const&)n_(i)).n_())){
      _out << "$var wire 1 ";
    }else{
      _out << "$var real 64 ";
    }
    _out << _codes[i] << " ";
    _out << n_(i)->short_label(); // BUG. encode?
    _out << " $end\n";
  }
  _out << "$upscope $end\n";
  _out << "$enddefinitions $end\n";
  _out << "$dumpvars\n";
}
/*--------------------------------------------------------------------------*/
char logic_value(LOGIC_NODE_BASE const& n)
{
  switch (n.lv()) {
  case lv10:
  case lv00: // fall-through
  case lvZ0: // fall-through
  case lvX0: // fall-through
    return '0';
  case lv01:
  case lvX1: // fall-through
  case lv11: // fall-through
  case lvZ1: // fall-through
    return '1';
  case lvZZ:
  case lv0Z: untested(); // fall-through
  case lvXZ: untested(); // fall-through
  case lv1Z: untested(); // fall-through
    return 'z';
  case lvXX:
  case lv0X: untested(); // fall-through
  case lv1X: untested(); // fall-through
  case lvZX: untested(); // fall-through
    return 'x';
  }
  return '?';
}
/*--------------------------------------------------------------------------*/
void DEV_VCDDUMP::tr_advance_recursive()
{
  if (tr_needs_advance()) {
    tr_advance();
  }else{
  }
}
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
void DEV_VCDDUMP::tr_advance()
{
  COMPONENT::tr_advance();
  bool q = false;
  assert(int(_change.size()) == matrix_nodes());
  for(int i=0; i<matrix_nodes(); ++i){
    _change[i] = false;
    if (auto l = dynamic_cast<LOGIC_NODE_BASE*>(n_(i).operator->())) {
      bool is_final = l->final_time() == _sim->_time0;
      bool is_lct   = l->last_change_time() == _sim->_time0;

      bool qi = is_final;
      qi |= is_lct && (l->lv() == 0);
      qi |= is_lct && (l->lv() == 1);
      qi |= is_lct && (l->lv() == 2);
      qi |= is_lct && (l->lv() == 3);

      if(qi) {
	q |= true;
	_change[i] = logic_value(*l); // ->lv(); // logic_value(*l);
	assert(_change[i]);
      }else{
      }
    }else{
      // always emit analog.
      _change[i] = 'r';
      q = true;
    }
  }
  if(q) {
    q_accept();
  }else{
  }
}
/*--------------------------------------------------------------------------*/
void DEV_VCDDUMP::tr_regress()
{
  incomplete();
  COMPONENT::tr_regress();
  bool q = false;
  for(int i=0; i<matrix_nodes(); ++i){
    auto l = dynamic_cast<LOGIC_NODE const*>(n_(i).operator->());
    if (!l){
      q = true;
    }else if(l->in_transit()) {
      q = true;
    }else{
    }
  }
  if(q) {
    q_accept();
  }else{
  }
}
/*--------------------------------------------------------------------------*/
std::string real_value(double value)
{
  if (value == 0.) {
    return "0.";
  }
  std::ostringstream text;
  text.imbue(std::locale::classic());
  text << std::setprecision(16) << value;
  return text.str();
}
/*--------------------------------------------------------------------------*/
/* tr_accept: This runs after everything has passed "review".
 * It sets up and queues transitions, and sometimes determines logic states.
 */
void DEV_VCDDUMP::tr_accept()
{
  bool ne = false;
  for (int i = 0; i < int(_change.size());  ++i) {
    if(_change[i]){
      ne = true;
      break;
    }else{
    }
  }

  if(!_sim->_time0){
    if(int(_change.size()) < matrix_nodes()){
      _change.resize(matrix_nodes());
      // initial?
      dump_signal_names();


      for (int i = 0;  i < matrix_nodes();  ++i) {
	//      _out << n_(i)->long_label() << "\n";
	auto l = dynamic_cast<LOGIC_NODE_BASE const*>(cn_(i).n_());
	if(!l){
	  _out << "r" << real_value(n_(i).v0()) << " " << _codes[i] << "\n";
	} else {
	  _out << logic_value(*l) << _codes[i] << "\n";
	}
      }
      _out << "$end\n";
    }else{
    }
    _prev = 0;
    if(!_sim->_time0){
    }else{
    }
  }else if(!ne){
  }else if(_prev < _sim->_time0){
    // BUG. the unit ought to be latched at instanciation time.
    int ticks = int(std::round(_sim->_time0 / OPT::time_unit));
    _out << "#" << ticks << "\n";

    for (int i = 0;  i < matrix_nodes();  ++i) {
      auto l = dynamic_cast<LOGIC_NODE_BASE const*>(cn_(i).n_());
      if(!l){
	_out << "r" << real_value(n_(i).v0()) << " " << _codes[i] << "\n";
      }else if(_change[i]){
	_out << _change[i] << _codes[i] << "\n";
      } else {
	// no change
      }
    }
  }else{
  }
  _prev = _sim->_time0;
}
/*--------------------------------------------------------------------------*/
void DEV_VCDDUMP::tr_final()
{
  _out.flush();
}
/*--------------------------------------------------------------------------*/
class LOGIC_NONE : public COMMON_LOGIC {
private:
  explicit LOGIC_NONE(const LOGIC_NONE&p):COMMON_LOGIC(p){++_count;}
  COMMON_COMPONENT* clone()const override { return new LOGIC_NONE(*this);}
public:
  explicit LOGIC_NONE(int c=0)		  :COMMON_LOGIC(c) {}
  LOGICVAL logic_eval(const node_l*, int)const override {untested();
    return lvXX;
  }
  std::string name()const override	  {untested();return "vcd";}
}none(CC_STATIC);
/*--------------------------------------------------------------------------*/
static DEV_VCDDUMP p1(&none);
static DISPATCHER<CARD>::INSTALL d1(&device_dispatcher, "__vcddump", &p1);
/*--------------------------------------------------------------------------*/
// vim:ts=8:sw=2:noet:
}
/*--------------------------------------------------------------------------*/
static bool newly_stable[lvXX+1][lvXX+1] = { // oldlv, _lv
  /*       s0     rise   fall   s1     u */
  /* s0 */{false, false, false, true,  false},
  /*rise*/{false, false, false, true,  false},
  /*fall*/{true,  false, false, false, false},
  /* s1 */{true,  false, false, false, false},

  /* u  */{true,  false, false, true,  false},
  /* u  */{true,  false, false, true,  false},
  /* u  */{true,  false, false, true,  false},
  /* u  */{true,  false, false, true,  false},

  /* u  */{true,  false, false, true,  false},
  /* u  */{true,  false, false, true,  false},
  /* u  */{true,  false, false, true,  false},
  /* u  */{true,  false, false, true,  false},

  /* u  */{true,  false, false, true,  false},
  /* u  */{true,  false, false, true,  false},
  /* u  */{true,  false, false, true,  false},
  /* u  */{true,  false, false, true,  false}
};
/*--------------------------------------------------------------------------*/
inline bool LOGIC_NODE::just_reached_stable() const
{
  return newly_stable[old_lv()][lv()];
}

/*--------------------------------------------------------------------------*/
// vim:ts=8:sw=2:noet:
