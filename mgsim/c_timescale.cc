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
 */
#include "u_parameter.h"
#include "c_comand.h"
#include "e_cardlist.h"
#include "globals.h"
/*--------------------------------------------------------------------------*/
namespace{
int repeat;
class TIMESCALE : public CMD {
public:
  void do_it(CS& cmd, CARD_LIST* scope)override {
    PARAMETER<double> unit, res;
    cmd >> res >> '/' >> unit;
    unit.e_val(0., scope->params());
    res.e_val(0., scope->params());
    if(unit>=res) {
    }else{ untested();
    }
    OPT::time_unit = unit;
    OPT::dtmin = res;
    if(repeat==1){itested();
      error(bWARNING, "repeat `timescale does not work as expected\n");
    }else{
    }
    ++repeat;
  }
}tu;
DISPATCHER<CMD>::INSTALL dtu(&command_dispatcher, "`timescale", &tu);
/*--------------------------------------------------------------------------*/
} // namespace
/*--------------------------------------------------------------------------*/
// vim:ts=8:sw=2:noet:
