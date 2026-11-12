/*
 *  interact_message_in_proxy.cpp
 *
 *  This file is part of NEST.
 *
 *  Copyright (C) 2004 The NEST Initiative
 *
 *  NEST is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  NEST is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with NEST.  If not, see <http://www.gnu.org/licenses/>.
 *
 */

#include "interact_message_in_proxy.h"

#ifdef HAVE_NEST_INTERACT

// External includes:
#include <nest_interact.h>

// Includes from libnestutil:
#include "compose.hpp"
#include "logging.h"

// Includes from nestkernel:
#include "kernel_manager.h"
#include "nest_impl.h"


namespace nest
{
void
register_interact_message_in_proxy( const std::string& name )
{
  register_node_model< interact_message_in_proxy >( name );
}

/* ----------------------------------------------------------------
 * Default constructors defining default parameters and state
 * ---------------------------------------------------------------- */

interact_message_in_proxy::Parameters_::Parameters_()
  : port_name_( "message_in" )
  , acceptable_latency_( 0.0 )
{
}

interact_message_in_proxy::State_::State_()
  : published_( false )
  , port_width_( -1 )
{
}


/* ----------------------------------------------------------------
 * Parameter extraction and manipulation functions
 * ---------------------------------------------------------------- */

void
interact_message_in_proxy::Parameters_::get( Dictionary& d ) const
{
  d[ names::port_name ] = port_name_;
  d[ names::acceptable_latency ] = acceptable_latency_;
}

void
interact_message_in_proxy::Parameters_::set( const Dictionary& d, State_& s, Node* node )
{
  if ( not s.published_ )
  {
    d.update_value( names::port_name, port_name_ );
    update_value_param( d, names::acceptable_latency, acceptable_latency_, node );
  }
}

void
interact_message_in_proxy::State_::get( Dictionary& d ) const
{
  d[ names::published ] = published_;
  d[ names::port_width ] = port_width_;
}

void
interact_message_in_proxy::State_::set( const Dictionary&, const Parameters_&, Node* )
{
}


/* ----------------------------------------------------------------
 * Default and copy constructor for node
 * ---------------------------------------------------------------- */

interact_message_in_proxy::interact_message_in_proxy()
  : DeviceNode()
  , P_()
  , S_()
{
}

interact_message_in_proxy::interact_message_in_proxy( const interact_message_in_proxy& n )
  : DeviceNode( n )
  , P_( n.P_ )
  , S_( n.S_ )
{
}


/* ----------------------------------------------------------------
 * Node initialization functions
 * ---------------------------------------------------------------- */

void
interact_message_in_proxy::init_buffers_()
{
}

void
interact_message_in_proxy::pre_run_hook()
{
  // only publish the port once,
  if ( not S_.published_ )
  {
    nest_interact::Setup* s = kernel().interact_manager.get_interact_setup();
    if ( s == 0 )
    {
      throw InteractSimulationHasRun( get_name() );
    }

    V_.MP_ = s->publishMessageInput( P_.port_name_ );

    if ( not V_.MP_->isConnected() )
    {
      throw InteractPortUnconnected( get_name(), P_.port_name_ );
    }

    if ( not V_.MP_->hasWidth() )
    {
      throw InteractPortHasNoWidth( get_name(), P_.port_name_ );
    }

    S_.port_width_ = V_.MP_->width();

    // NEST Interact wants seconds, NEST has miliseconds
    double acceptable_latency = P_.acceptable_latency_ / 1000.0;

    V_.MP_->map( &B_.message_handler_, acceptable_latency );
    S_.published_ = true;

    std::string msg = String::compose(
      "Mapping NEST Interact input port '%1' with width=%2 and acceptable latency=%3 "
      "ms.",
      P_.port_name_,
      S_.port_width_,
      P_.acceptable_latency_ );
    LOG( VerbosityLevel::INFO, "interact_message_in_proxy::pre_run_hook()", msg.c_str() );
  }
}

}  // namespace nest

#endif
