/*                               -*- C++ -*-
 * Copyright (C) 2001 Albert Davis
 *               2026 Felix Salfelder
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
 * common logic overlay for VAMS
 */
#ifndef E_LOGIC_H_
#define E_LOGIC_H_
#include <e_logic.h>
#include "e_logicmod.h" // needed?
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
class COMMON_LOGIC_ : public COMMON_LOGIC {
  double _time_unit{-1};
protected:
  explicit COMMON_LOGIC_(const COMMON_LOGIC_& p) : COMMON_LOGIC(p), _time_unit(p._time_unit) {}
  explicit COMMON_LOGIC_() : COMMON_LOGIC(){ untested();}
  explicit COMMON_LOGIC_(int i) : COMMON_LOGIC(i){}
  // COMMON_LOGIC* clone()const override { untested();return new COMMON_LOGIC_(*this);}
public:
  int compare(const COMMON& p)const override {
    auto x = prechecked_cast<COMMON_LOGIC_ const*>(&p);
    if(int c = COMMON_LOGIC::compare(p)){
      return c;
    }else if(_time_unit != x->_time_unit) {
      return (_time_unit < x->_time_unit)?-1:1;
    }else{
      return 0.;
    }
  }
//  void set_param_by_index(int, std::string&, int)override;
  void set_time_unit(double d) { untested(); assert(d>0.); _time_unit = d;}
  double time_unit()const { return _time_unit; }
  void set_param_by_index(int I, std::string& Value, int Offset)override {
    COMMON_LOGIC::set_param_by_index(I, Value, Offset);
    _time_unit = OPT::time_unit;
    assert(_time_unit>0.);
  }
/*--------------------------------------------------------------------------*/
public:
  void precalc_last(PARAM_LIST const* scope) override {
    COMMON_LOGIC::precalc_last(scope);
//    _delay.e_val(1, scope);
    if(has_model()){
      const MODEL_LOGIC* m = dynamic_cast<MODEL_LOGIC const*>(model());
      _real_delay = m->delay;
    }else if(_time_unit != -1){
      _real_delay = _time_unit;
    }else{
      error(bWARNING, "falling back to timeunit 1e-9\n");
      _real_delay = 1e-9;
    }
    _real_delay *= delay_arg();
  }
};
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
#endif
// vim:ts=8:sw=2:noet:
