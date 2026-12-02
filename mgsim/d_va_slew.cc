/*                     -*- C++ -*-
 * Copyright (C) 2023 Felix Salfelder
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
 * DEV_SLEW: slew filter stub
 */
#include <globals.h>
#include <e_storag.h>
#include <bm.h>
#include "d_va.h"
/*--------------------------------------------------------------------------*/
namespace {
/*--------------------------------------------------------------------------*/
class COMMON_SLEW : public EVAL_BM_BASE {
public:
  PARAMETER<double> _max_pos;
  PARAMETER<double> _max_neg;

private:
  explicit COMMON_SLEW(COMMON_SLEW const& c) :
    EVAL_BM_BASE(c),
    _max_pos(c._max_pos),
    _max_neg(c._max_neg) {
  }
public:
  explicit COMMON_SLEW(int c) : EVAL_BM_BASE(c) { }
  //explicit COMMON_SLEW(COMMON_COMPONENT* next=nullptr) : EVAL_BM_BASE(next) { untested();
  //  trace2("COMMON_SLEW", this, next);
  //  assert(!dynamic_cast<COMMON_SLEW*>(next));
  //}
  COMMON_SLEW* clone()const override { return new COMMON_SLEW(*this); }
  ~COMMON_SLEW() { }

  std::string name()const override { untested(); return "slew"; }
//  void set_name(std::string const& n) { untested(); _name = n; }
  bool operator==(COMMON_COMPONENT const&x)const override {
    return !COMMON_SLEW::compare(x);
  }
  bool operator<(const COMMON_COMPONENT&x)const override {
    return COMMON_SLEW::compare(x)<0;
  }
  int compare(const COMMON_COMPONENT&x)const override {
    int c = EVAL_BM_BASE::compare(x);
    if(c){
      return c;
    }else{
    }
    auto p = prechecked_cast<COMMON_SLEW const*>(&x);
    assert(p);
    if((c = _max_pos.compare(p->_max_pos))){
      return c;
    }else if((c = _max_neg.compare(p->_max_neg))){
      return c;
    }else{
    }
    return 0;
  }
  bool has_less()const override {return true;}

public: // value handling
  bool use_obsolete_callback_print()const override	{ untested(); return false;}

private: // param overrides, EVAL_BM_BASE?
  std::string param_value(int I)const override { untested();
    switch (I) {
    case 0:  return _max_pos.string();
    case 1:  return _max_neg.string();
    default: return EVAL_BM_BASE::param_value(I-2);
    }
  }
  std::string param_name(int I)const override { untested();
    switch (I) {
    case 0:  return "max_pos";
    case 1:  return "max_neg";
    default: return EVAL_BM_BASE::param_name(I-2);
    }
  }
  std::string param_name(int I, int j)const override { untested();
    if(j) { untested();
      return param_name(I);
    }else{ untested();
      return EVAL_BM_BASE::param_name(I-2, j);
    }
  }
  bool param_is_printable(int I)const override { untested();
    switch (I) {
    case 0: return true;
    case 1: return true;
    default: return EVAL_BM_BASE::param_is_printable(I-2);
    }
  }
  void set_param_by_index(int I, std::string& Value, int offset)override { untested();
    if(I==0){ untested();
      _max_pos = Value;
    }else if(I==1){ untested();
      _max_neg = Value;
    }else{ untested();
      EVAL_BM_BASE::set_param_by_index(I-2, Value, offset+2);
    }
  }
  int set_param_by_name(std::string Name, std::string Value)override {
    if(Name == "max_pos"){
      _max_pos = Value;
      return 0;
    }else if(Name == "max_neg"){
      _max_neg = Value;
      return 1;
    }else{ untested();
      return EVAL_BM_BASE::set_param_by_name(Name, Value) + 1;
    }
  }
  void precalc_last(PARAM_LIST const* par_scope)override {
    e_val(&_max_pos, 1., par_scope);
    e_val(&_max_neg, -1., par_scope);
  }
}cv(CC_STATIC);
/*--------------------------------------------------------------------------*/
// just DEV_CPOLY_G + common?
class DEV_SLEW : public DEV_CPOLY_G {
  double* _states{nullptr};
  double* _values{nullptr};
  int _n_states{0};
  int _n_values{0};
//  int _n_ports{2};
  FPOLY1   _i[OPT::_keep_time_steps];
  bool _clip0;
  bool _clip1;
private:
  explicit DEV_SLEW(const DEV_SLEW& p) : DEV_CPOLY_G(p) {}
public:
  explicit DEV_SLEW(COMMON_COMPONENT* c) : DEV_CPOLY_G(c) {}
  // explicit DEV_SLEW() :ELEMENT() { untested();}
private: // override virtual
  char	   id_letter()const override	{ untested();unreachable(); return '\0';}
  std::string value_name()const override { untested();unreachable(); return "";}
  std::string dev_type()const override	{unreachable(); return "slew";}
  CARD*	   clone()const override	{return new DEV_SLEW(*this);}
  std::string port_name(int i)const override { untested();
    assert(i >= 0);
    assert(i < max_nodes());
    static std::string names[] = {"out0", "out1", "in0", "in1" };
    return names[i];
  }
  int	   max_nodes()const override	{return 4;}
  int	   min_nodes()const override	{return 0;}
//  int	   matrix_nodes()const override	{return _n_ports*2;}
  int	   net_nodes()const override	{return _net_nodes;}
  int	   ext_nodes()const override	{return _n_ports*2;}
  void set_parameters(const std::string& Label, CARD* Parent,
		      COMMON_COMPONENT* Common, double Value,
		      int state_count, double state[],
		      int node_count, const node_t nodes[])override;

  void expand_first()override {
    DEV_CPOLY_G::expand_first();
    _n_ports = 2; // net_nodes()/2; // BUG. current?
    if(!DEV_CPOLY_G::_values){ untested();
      DEV_CPOLY_G::_values = new double[_n_ports + 1]; // memory leak
    }else{ untested();
    }
  }
  // void	   tr_iwant_matrix() override;
  void     tr_load()override;
  void     tr_unload()override;
  // void	   ac_iwant_matrix() override;
  bool	   do_tr()override;
  void	   tr_begin()override {
    auto cc = prechecked_cast<COMMON_SLEW const*>(common());
    assert(cc);
    _loss0 = _loss1 = 0;
    if(!_states){
      incomplete();
      _states = new double[5];
      _n_states = 5;
      _states[3] = cc->_max_pos;
      _states[4] = cc->_max_neg;
      trace2("begin", _states[3], _states[4]);
    }else{
    }
    ELEMENT::tr_begin();
    // _method_a = method_select[OPT::method][_method_u];
    for (int i = 0;  i < OPT::_keep_time_steps;  ++i) {
      _i[i] = FPOLY1(0., 0., 0.);
    }
    // _m1 = _m0 = CPOLY1(0., 0., 0.);
    set_constant(false);
  }
/*--------------------------------------------------------------------------*/
  TIME_PAIR tr_review()override; //		{ untested();return _time_by.reset();}//BUG//review(_i0.f0, _it1.f0);}
				 //
  double  tr_involts()const override;
  double  tr_involts_limited()const override;
  COMPLEX ac_involts()const override { untested();unreachable(); return 0.;}
  double  tr_probe_num(const std::string&)const override;
/*--------------------------------------------------------------------------*/
  void dc_advance() override {
    ELEMENT::dc_advance();

    for (int i = 1;  i < OPT::_keep_time_steps;  ++i) {
      _i[i] = _i[0];
    }
  }
  void tr_advance() override {
    ELEMENT::tr_advance();

    for (int i=OPT::_keep_time_steps-1; i>0; --i) {
      _i[i] = _i[i-1];
    }
  }
  void    do_ac()override;
  void    ac_load()override;
private:
  void set_clip(bool x=true) { _clip0 = x; }
  bool clip()const { return _clip0; }

  void store_values(){
    ELEMENT::store_values();
    _clip1 = _clip0;
  }
}slew(&cv);
DISPATCHER<CARD>::INSTALL d4(&device_dispatcher, "__va_slew", &slew);
/*--------------------------------------------------------------------------*/
void DEV_SLEW::set_parameters(const std::string& Label, CARD *Owner,
				   COMMON_COMPONENT *Common, double Value,
				   int num_states, double states[],
				   int num_nodes, const node_t nodes[])
{
  _n_states = 1 + num_nodes/2;
  DEV_CPOLY_G::set_parameters(Label, Owner, Common, Value,
      _n_states, states, num_nodes, nodes);
//  assert(!n_nodes);
  // 2 states for first node pair, one for each subsequent.
  // then... args

//  _n_ports = 0;
  bool first_time = !_states;
  _n_values = num_states - _n_states;
  _values = states + (1 + num_nodes/2);
  trace2("DEV_SLEW::set_parameters", _n_values, _n_states);

  set_label(Label);
  set_owner(Owner);
  set_value(Value);
  attach_common(Common);

  if (first_time) {
  }else{itested();
    assert(net_nodes() == 0);
    // assert could fail if changing the number of nodes after a run
  }

  _states = states;
}
/*--------------------------------------------------------------------------*/
double DEV_SLEW::tr_involts()const
{
  if(_values) {
    return *_values;
  }else{
    return dn_diff(n_(IN1).v0(), n_(IN2).v0());
  }
}
/*--------------------------------------------------------------------------*/
double DEV_SLEW::tr_involts_limited()const
{ untested();
  if(_values) { untested();
    return *_values;
  }else{ untested();
    return volts_limited(n_(IN1), n_(IN2));
  }
}
/*--------------------------------------------------------------------------*/
#if 0
void DEV_SLEW::tr_iwant_matrix()
{
  if(_values) {
    // subdevice..
  }else{
    tr_iwant_matrix_active();
  }
}
#endif
/*--------------------------------------------------------------------------*/
void DEV_SLEW::tr_load()
{
  if(_values) {
    // "legacy". no ports. WIP
  }else if(clip()){ untested();
    assert(!_m0.c1);
    tr_load_active();
    tr_load_source(); // "cs" only c0.
  }else{ untested();
    tr_load_active(); // "vccs" only c1.
    assert(!_m0.c0);
    tr_load_source();
  }
}
/*--------------------------------------------------------------------------*/
void DEV_SLEW::tr_unload()
{ untested();
  if(clip()){ untested();
  }else{untested();
    tr_unload_active();
  }
}
/*--------------------------------------------------------------------------*/
bool DEV_SLEW::do_tr()
{
  auto cc = prechecked_cast<COMMON_SLEW const*>(common());
  assert(cc);
  _y[0].f1 = 0; // _vy0[1]; // another state, capacity.?
  
  set_clip(false);
  if(_values){
    trace5("DEV_SLEW::do_tr1", _sim->_time0, _y[0].f0, _y[1].f0, _states[2], _values[0]);
  }else{
    _states[2] = tr_involts();
  }

  if(_sim->is_advance_iteration()){ untested();
    // return true;
  }else if( CKT_BASE::_sim->analysis_is_static() ) {
    assert(_sim->_time0 == 0.);
    // std::fill_n(_states+1, _n_states-1, 0.);
    _states[0] = tr_involts();
    _states[1] = 1.;
  } else {
    assert (!CKT_BASE::_sim->analysis_is_ac());
    double slope = ( tr_involts() - _i[1].f0 ) / _dt;
    trace4("DEV_SLEW::do_tr0", _sim->_time0, _states[2], _dt, tr_involts());

    double sl_min, sl_max;
    if(!_values){ untested();
      sl_max = cc->_max_pos;
      sl_min = cc->_max_neg;
    }else if(_n_values > 2){
      sl_max = _values[1];
      sl_min = _values[2];
    }else if(_n_values > 1){
      sl_max = _values[1];
      sl_min = -sl_max;
    }else{ untested();
      sl_max = 1e99;
      sl_min = -sl_max;
    }
    if(_values)
    trace4("DEV_SLEW::do_tr", _values[1], _values[2], slope, _n_states);
    trace5("DEV_SLEW::do_tr", sl_min, sl_max, slope, _n_states, _n_values);

    if(_n_states < 3){ untested();
      incomplete();
    }else if(slope > sl_max){
      _states[0] = _i[1].f0 + sl_max * _dt;
      _states[1] = 0.;
      set_clip();
      trace3("DEV_SLEW::do_tr3", _sim->_time0, _states[0], _values[0]);
    }else if(slope < sl_min){
      _states[0] = _i[1].f0 + sl_min * _dt;
      _states[1] = 0.;
      set_clip();
      trace3("DEV_SLEW::do_tr4", _sim->_time0, _states[0], _values[0]);
    }else{
      _states[0] = tr_involts();
      _states[1] = 1.;
      trace1("DEV_SLEW::do_tr5", tr_involts());
    }
    _m0.c0 = _states[0];
    _m0.c1 = _states[1];

    _y[0].f1 = slope;
  }

  if(_values){
    trace3("DEV_SLEW::do_tr2", _sim->_time0, _states[0], _values[0]);
    _i[0].f0 = _states[0]; // "output"
    _y[0].f0 = _values[0]; // "input"
  }else{
  }

  double ev = _i[0].f0 = _states[0]; // accept?

  if(_values) {
  }else{
      // legacy..
    _y[0].f0 = _states[2];

    if(clip()) { //  tr_finish_tdv(this, ev); // belongs into common.
      _y[0] = FPOLY1(CPOLY1(/*ioffset*/(_y[0].x), 0., ev));
      // tr_final_adjust(&(d->_y[0]), false);
    }else{
      _y[0] = FPOLY1(ev, 0., 1.);
      // tr_final_adjust(&(d->_y[0]), false);
    }
  }

  if(_values) {
    // legacy
    q_load();
  }else{
    _y[0].f0 = _states[0]; // ??
    store_values(); // from vccs
    q_load();
    _m0 = CPOLY1(_y[0]);
  }

  if(_values) {
    // legacy..
  }else if(clip()){
    _m0.c0 = _states[0];
    _m0.c1 = 0;
      // _m0.c0 = -_loss0 * _y[0].f1; DEV_CS
  }else{
    assert(_m0.c1 == 1);
    _m0.c0 = 0;
    _m0.c1 = 1;
    assert(!clip());
  }

  return true;//do_tr_con_chk_and_q();
}
/*--------------------------------------------------------------------------*/
TIME_PAIR DEV_SLEW::tr_review()
{
  ELEMENT::tr_review();

  auto cc = prechecked_cast<COMMON_SLEW const*>(common());
  assert(cc);

  double sl_min, sl_max;
  if(!_values){
    sl_max = cc->_max_pos;
    sl_min = cc->_max_neg;
  }else if(_n_states > 4){
    sl_max = _values[1];
    sl_min = _values[2];
  }else if(_n_states > 3){
    sl_max = _values[1];
    sl_min = -sl_max;
  }else{
    sl_max = 1e99;
    sl_min = -sl_max;
  }

  double slope_in = ( _y[0].f0 - _y[1].f0 ) / _dt;

  if(_n_states <= 3){
  }else if(ELEMENT::_time[0] == 0){
  }else if(_i[0].f0 < _y[0].f0){
    if(slope_in - sl_max < 0){
      double cross = (_y[0].f0 - _i[0].f0) / (sl_max - slope_in);
      assert(cross>0);
      double new_evt = ELEMENT::_time[0] + cross;
      _time_by.min_event(new_evt);
    }else{ untested();
    }
  }else if(_i[0].f0 > _y[0].f0){
    if(slope_in - sl_min > 0){
      double cross = (_y[0].f0 - _i[0].f0) / (sl_min - slope_in);
      assert(cross>0);
      double new_evt = ELEMENT::_time[0] + cross;
      _time_by.min_event(new_evt);
    }else{
    }
  }else if(slope_in > sl_max){ untested();
  }else if(slope_in < sl_min){ untested();
  }else{ untested();
  }

  return _time_by;
}
/*--------------------------------------------------------------------------*/
double DEV_SLEW::tr_probe_num(const std::string& x)const
{
  if (Umatch(x, "clip ")) {
    return clip();
  }else if (Umatch(x, "out ")) {
    return _states[0];
  }else{
    return ELEMENT::tr_probe_num(x);
  }
}
/*--------------------------------------------------------------------------*/
void DEV_SLEW::do_ac()
{
  DEV_CPOLY_G::do_ac();
  incomplete();
  if(clip()){
    _acg = 0.; // _values[1];
  }else{
    _acg = 1.; // _values[1];
  }
}
/*--------------------------------------------------------------------------*/
void DEV_SLEW::ac_load()
{ untested();
  trace1("DEV_SLEW::ac_load", _n_ports);
  DEV_CPOLY_G::_values[2] = _acg.real();
  return  DEV_CPOLY_G::ac_load();
  incomplete();
  ac_load_passive();
  for (int i=2; i<=_n_ports; ++i) { untested();
    trace2("DEV_SLEW::ac_load", i, _values[i]);
    ac_load_extended(n_(OUT1), n_(OUT2), n_(2*i-2), n_(2*i-1), _values[i]);
  }
}
/*--------------------------------------------------------------------------*/
} // namespace
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
// vim:ts=8:sw=2:noet:
