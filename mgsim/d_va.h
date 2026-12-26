/*                                 -*- C++ -*-
 * Copyright (C) 2001 Albert Davis
 *               2023 Felix Salfelder
 * Author: Albert Davis <aldavis@gnu.org>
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
 * DEV_CPOLY_G
 * number of nodes = 2*n_ports
 * number of val, ov = n_ports+1
 * val[0] is the constant part, val[1] is self admittance,
 *   val[2+] are transadmittances, up to n_ports
 * node[0] and node[1] are the output.
 * node[2] up are inputs.
 * node[2*i] and node[2*i+1] correspond to val[i+1]
 */
#include "e_va.h" // TODO
#include <globals.h>
#include <e_elemnt.h>
/*--------------------------------------------------------------------------*/
inline node_t* root(node_t const* n)
{
  node_t* m = const_cast<node_t*>(n);
  return &m->root();
}
/*--------------------------------------------------------------------------*/
namespace {
/*--------------------------------------------------------------------------*/
class DEV_CPOLY_G : public ELEMENT {
protected:
  double*  _values{nullptr};     // from parent
  double*  _old_values{nullptr}; // local, loaded
  int	   _n_ports{0};
  int	   _n_current_inputs{0};
  double   _time;
  node_t*  _nN{nullptr};
protected: // possibly defer to specialisation
  std::vector<ELEMENT const*> _input;
#ifndef NDEBUG
  int _reason{0};
#endif
  bool _p0_is_cc{false};
protected:
  explicit DEV_CPOLY_G(const DEV_CPOLY_G& p);
  explicit DEV_CPOLY_G(COMMON_COMPONENT* c) : ELEMENT(c) {}
public:
  explicit DEV_CPOLY_G();
  ~DEV_CPOLY_G();
protected: // override virtual
  char	   id_letter()const override	{ untested();unreachable(); return '\0';}
  std::string value_name()const override{return "";}
  std::string dev_type()const override	{ untested();unreachable(); return "cpoly_g";}
  int	   max_nodes()const override	{return net_nodes();}
  int	   ext_nodes()const override	{return _n_ports*2;}
  int	   min_nodes()const override	{return net_nodes();}
  int	   matrix_nodes()const override	{ return ext_nodes() + int_nodes();}
  int	   net_nodes()const override	{return _net_nodes;}
  bool     p0_is_cc()const		{return _p0_is_cc;}
  CARD*	   clone()const override	{ untested();return new DEV_CPOLY_G(*this);}
  void	   tr_iwant_matrix()override	{tr_iwant_matrix_shunt(); tr_iwant_matrix_control();}
  bool	   do_tr()override;
  void	   tr_load()override;
  void	   tr_unload()override;
  double   tr_involts()const override	{ untested();unreachable(); return NOT_VALID;}
  double   tr_involts_limited()const override { untested();unreachable(); return NOT_VALID;}
  double   tr_amps()const override;
  void	   ac_iwant_matrix()override	{ac_iwant_matrix_shunt(); ac_iwant_matrix_control();}
  void	   ac_load()override;
  COMPLEX  ac_involts()const override	{itested(); return NOT_VALID;}
  COMPLEX  ac_amps()const override	{itested(); return NOT_VALID;}
  node_t& n_(int i)const override {
    assert(_nN); assert(i>=0); assert(i<net_nodes() || _nN == ELEMENT::_nodes); return _nN[i];
  }

  bool has_iv_probe()const override { untested();return true;}
  void expand()override;
  void expand_last()override;
  void expand_current_port(int i, std::string const& n);

  void set_port_by_index(int i, /*const*/ std::string& s) override {
    // _net_nodes
    _nN = ELEMENT::_nodes;
    ELEMENT::set_port_by_index(i, s);
  }
  void set_param_by_index(int i, std::string&, int j)override {
    assert(i==123457);
    if(j){
      _loss0 = 1./OPT::shortckt;
    }else{
      _loss0 = 0.;
    }
  }
private:
  int first_current_port()const { return (_n_ports - _n_current_inputs)*2; }
  int last_current_port()const { return 2*_n_ports - _n_current_inputs; }
  bool node_is_connected(int i)const override {
    if(i < net_nodes() - _n_current_inputs){
      return ELEMENT::node_is_connected(i);
    }else if(i < net_nodes()) {
      return true; // no names set // BUG.
    }else{ untested();
      return false;
    }
  }
  std::string port_name(int)const override {untested();
    incomplete();
    unreachable();
    return "";
  }
  double tr_probe_num(const std::string& x)const override;
public:
  void set_parameters(const std::string& Label, CARD* Parent,
		      COMMON_COMPONENT* Common, double Value,
		      int state_count, double state[],
		      int node_count, const node_t nodes[])override;
  //		      const double* inputs[]=0);
protected:
  double abstol() const{ untested();
    auto cv = prechecked_cast<COMMON_VASRC const*>(common());
    assert(cv); // TODO: give feedback
    return cv->flow_abstol();
  }
  bool do_tr_con_chk_and_q();
}; // DEV_CPOLY_G;
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
DEV_CPOLY_G::DEV_CPOLY_G(const DEV_CPOLY_G& p)
  :ELEMENT(p),
   _values(nullptr),
   _old_values(nullptr),
   _n_ports(p._n_ports),
   _time(NOT_VALID),
   _nN(_nodes)
{
  // not really a copy .. only valid to copy a default
  // too lazy to do it right, and that's all that is being used
  // to do it correctly requires a deep copy
  // just filling in defaults is better than a shallow copy, hence this:
  assert(!p._values);
  assert(!p._old_values);
  assert(p._n_ports == 0);
}
/*--------------------------------------------------------------------------*/
inline DEV_CPOLY_G::DEV_CPOLY_G()
  :ELEMENT(),
   _values(nullptr),
   _old_values(nullptr),
   _n_ports(0),
   _time(NOT_VALID),
   _nN(_nodes)
{
}
/*--------------------------------------------------------------------------*/
void DEV_CPOLY_G::expand()
{
  ELEMENT::expand();
  if(_n_current_inputs){
    q_expand_last();
  }else{
  }
}
/*--------------------------------------------------------------------------*/
void DEV_CPOLY_G::expand_last()
{
  int k = _n_current_inputs;
  std::vector<std::string> current_port_names(k);
  int  net_nodes_ =  _n_ports*2 - _n_current_inputs;
  while(k--){
    int which = net_nodes_-k-1;
    assert(which < matrix_nodes());
    assert(root(&n_(which)));
    // assert(n_(which).e_()!=INVALID_NODE);
    current_port_names[k] = root(&n_(which))->short_label();
    assert(current_port_names[k][0]!='?');
    assert(current_port_names[k]!="electrical");
  }
  // squeeze in current ports.
  for(int i=0; i<_n_current_inputs; ++i) {
    if(i == 0 && _p0_is_cc ){
    }else{
      expand_current_port(i, current_port_names[i]);
    }
  }
  ELEMENT::expand_last(); // internal nodes allocated here (kludge)
}
/*--------------------------------------------------------------------------*/
void DEV_CPOLY_G::expand_current_port(int i, std::string const& input_label)
{
//  assert(input_label == _current_port_names[i]);
  ELEMENT const* input = _input[i];

  int in1 = first_current_port() + 2*i;
  int in2 = in1 + 1;

  assert (input_label != "");
  CARD const* e = find_in_my_scope(input_label);
  input = dynamic_cast<const ELEMENT*>(e);

  if (!e) {untested();
    throw Exception(long_label() + ": " + input_label + " does not exist");
  }else if (!input) {untested();
    throw Exception(long_label() + ": " + input_label + " cannot be used as current probe");
  }else if (input->subckt()) {untested();
    throw Exception(long_label() + ": " + input_label
		    + " has a subckt, cannot be used as current probe");
  }else if (input->has_inode()) {itested();
    n_(in1) = input->n_(input->ext_nodes());
    n_(in2).set_to_ground(nullptr);
    assert(n_(in2).is_grounded());
  }else if (input->has_iv_probe()) {
    n_(in1) = input->n_(OUT1);
    n_(in2) = input->n_(OUT2);
  }else{ untested();
    throw Exception(long_label() + ": " + input_label + " cannot be used as current probe");
  }
}
/*--------------------------------------------------------------------------*/
DEV_CPOLY_G::~DEV_CPOLY_G()
{
  delete [] _old_values;
  if (matrix_nodes() > NODES_PER_BRANCH
   || net_nodes() > NODES_PER_BRANCH) {
    delete [] _nN;
  }else{
    // it is part of a base class
  }
}
/*--------------------------------------------------------------------------*/
bool DEV_CPOLY_G::do_tr_con_chk_and_q()
{ untested();
  q_load();
#ifndef NDEBUG
  _reason = 0;
#endif

  assert(_old_values);
  set_converged(conchk(_time, _sim->_time0));
  _time = _sim->_time0; // BUG
  if(converged()){ untested();
    set_converged(conchk(_old_values[0], _values[0], abstol()));
#ifndef NDEBUG
    if(!converged()){ untested();
      _reason = 1;
      trace4("not converged", long_label(), _old_values[0], _values[0], abstol());
    }else{ untested();
    }
#endif
  }else{ untested();
  }
  for (int i=1; converged() && i<=_n_ports; ++i) { untested();
    // if(i==0){ untested();
    // }else if(_old_values[i] * _values[i] < 0.){ untested();
    //   trace4("sign change", long_label(), i, _old_values[i], _values[i]);
    // }else{ itested();
    // }
    set_converged(conchk(_old_values[i], _values[i] /*, 0.?*/ ));
#ifndef NDEBUG
    if(!converged()){ untested();
      _reason = i;
      trace4("not converged", long_label(), i, _old_values[i], _values[i]);
    }else{ untested();
    }
#endif
  }
  return converged();
}
/*--------------------------------------------------------------------------*/
bool DEV_CPOLY_G::do_tr()
{ untested();
  assert(_values);
  assert(!_loss0);
  trace3("DCG::do_tr", long_label(), _values[0], _values[1]);

  _m0 = CPOLY1(0., _values[0], _values[1]);
  return do_tr_con_chk_and_q();
}
/*--------------------------------------------------------------------------*/
void DEV_CPOLY_G::tr_load()
{
  tr_load_passive();
  _old_values[0] = _values[0];
  _old_values[1] = _values[1];
  for (int i=2; i<=_n_ports; ++i) { untested();
    trace4("tr_load", long_label(), i, _values[i], _old_values[i]);
    tr_load_extended(n_(OUT1), n_(OUT2), n_(2*i-2), n_(2*i-1), &(_values[i]), &(_old_values[i]));
  }
}
/*--------------------------------------------------------------------------*/
void DEV_CPOLY_G::tr_unload()
{ untested();
  std::fill_n(_values, _n_ports+1, 0.);
  _m0.c0 = _m0.c1 = 0.;
  _sim->mark_inc_mode_bad();
  tr_load();
}
/*--------------------------------------------------------------------------*/
double DEV_CPOLY_G::tr_amps()const
{ untested();
  double amps = _m0.c0;
  for (int i=1; i<=_n_ports; ++i) { untested();
    amps += dn_diff(n_(2*i-2).v0(), n_(2*i-1).v0()) * _values[i];
  }
  return amps;
}
/*--------------------------------------------------------------------------*/
void DEV_CPOLY_G::ac_load()
{
  _acg = _values[1];
  ac_load_passive();
  for (int i=2; i<=_n_ports; ++i) {
    trace4("acload", long_label(), i, _values[i], _old_values[i]);
    ac_load_extended(n_(OUT1), n_(OUT2), n_(2*i-2), n_(2*i-1), _values[i]);
  }
}
/*--------------------------------------------------------------------------*/
/* set: set parameters, used in model building
 *
 * possible node layout..
 * i3 i2 i1 p n v1 v2 v3 br
 *    nodes ^
 *             net_nodes ^
 * p n v1p v1n v2p v2n i1 i2 i3 br
 *                    ext_nodes ^
 *
 * nodes=2 * states=1 => constant source
 * nodes=2 * states=2 => current or voltage controlled?
 *
 * funnel a label through nodes array??
 *
 */
static int count_pot_nodes(const node_t nodes[], int n_max)
{
  int i = 0;
  for(; i<n_max; ++i){
    node_t* nh = const_cast<node_t*>(&nodes[i]);
    if(dynamic_cast<CURRENT_CTRL const*>(root(nh)->operator->())){
     // if(dynamic_cast<CURRENT_CTRL const*>(nh->operator->())) ?
      break;
    }else{
    }
  }
  return i;
}
/*--------------------------------------------------------------------------*/
void DEV_CPOLY_G::set_parameters(const std::string& Label, CARD *Owner,
				 COMMON_COMPONENT *Common, double Value,
				 int n_states, double states[],
				 int n_nodes, const node_t nodes[])
  //				 const double* inputs[])
{
  for(int k =0; k < n_nodes; ++ k){
    trace4("CPOLY_G::set_parameters", long_label(), k, nodes[k].e_(), nodes[k].n_());
  }
  assert(n_nodes);
  bool first_time = (_net_nodes == 0);
  _net_nodes = short(n_nodes);

  set_label(Label);
  set_owner(Owner);
  set_value(Value);
  attach_common(Common);

  if (first_time) {
    _n_ports = n_states-1; // set net_nodes TODO
    int pot_nodes = count_pot_nodes(nodes, n_nodes);
    trace4("CPOLY_G::set_parameters", long_label(), n_nodes, n_states, pot_nodes);

    _n_current_inputs = n_nodes - pot_nodes;
    _input.resize(n_nodes - pot_nodes);

    if((pot_nodes == 2 && _n_current_inputs )|| _n_current_inputs == 1){
      auto cc = prechecked_cast<CURRENT_CTRL const*>(nodes[pot_nodes].operator->());
      assert(cc);
      assert(cc->short_label().size());
      if(cc->short_label() == short_label()){
	_p0_is_cc = true;
      }else{
      }

    }else{
    }

    assert(_n_ports == pot_nodes/2 + _n_current_inputs - _p0_is_cc);

    assert(!_old_values);
    _old_values = new double[n_states];

    assert(matrix_nodes() == 2* _n_ports
	|| matrix_nodes() == 2* _n_ports + 1); // branch.

    if (matrix_nodes() > NODES_PER_BRANCH
     || net_nodes() > NODES_PER_BRANCH) {
      _nN = new node_t[std::max(matrix_nodes(),net_nodes())];
    }else{
      // use the default node list, already set
    }      
  }else{
    assert(_n_ports == n_states-1);
    assert(_old_values);
    // assert(net_nodes() == n_nodes);
    assert(int(_input.size()) == n_states - 1 - n_nodes/2);
    // assert could fail if changing the number of nodes after a run
  }

  _values = states;
  std::fill_n(_values, n_states, 0.);
  std::fill_n(_old_values, n_states, 0.);
  assert(n_nodes <= net_nodes());
  // assert(n_nodes <= matrix_nodes());
  notstd::copy_n(nodes, n_nodes, _nN); // copy more in expand_last
  trace4("CPOLY_G::set_parameters", long_label(), net_nodes(), _n_ports, _n_current_inputs);
  assert(net_nodes() == _n_ports * 2 - _n_current_inputs + 2* _p0_is_cc);
  for(int k =0; k < n_nodes; ++ k){
    assert(nodes[k].e_() == _nN[k].e_());
  }
}
/*--------------------------------------------------------------------------*/
double DEV_CPOLY_G::tr_probe_num(const std::string& x)const
{
  CS cmd(CS::_STRING, x);
  if (Umatch(x, "loss ")) {
    return _loss0;
#ifndef NDEBUG
  }else if (Umatch(x, "conv ")) { untested();
    return converged();
  }else if (Umatch(x, "reason ")) { untested();
    return _reason;
#endif
  }else if (cmd.umatch("val")) {
    int nn = cmd.ctoi();
    return _values[nn]; // range??
  }else if (Umatch(x, "abstol ")) { untested();
    return abstol();
  }else{
    return ELEMENT::tr_probe_num(x);
  }
}
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
}
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
// vim:ts=8:sw=2:noet:
