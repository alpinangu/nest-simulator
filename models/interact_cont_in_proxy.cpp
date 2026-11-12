/*
 *  interact_cont_in_proxy.cpp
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

#include "interact_cont_in_proxy.h"

#ifdef HAVE_NEST_INTERACT

// Includes from libnestutil:
#include "compose.hpp"
#include "dict_util.h"
#include "logging.h"

// Includes from nestkernel:
#include "kernel_manager.h"
#include "nest_impl.h"


namespace nest
{
void
register_interact_cont_in_proxy( const std::string& name )
{
  register_node_model< interact_cont_in_proxy >( name );
}


/* ----------------------------------------------------------------
 * Default constructors defining default parameters and state
 * ---------------------------------------------------------------- */

interact_cont_in_proxy::Parameters_::Parameters_()
  : port_name_( "cont_in" )
{
}

interact_cont_in_proxy::State_::State_()
  : published_( false )
  , port_width_( -1 )
{
}

/* ----------------------------------------------------------------
 * Parameter extraction and manipulation functions
 * ---------------------------------------------------------------- */

void
interact_cont_in_proxy::Parameters_::get( Dictionary& d ) const
{
  d[ names::port_name ] = port_name_;
}

void
interact_cont_in_proxy::Parameters_::set( const Dictionary& d, State_& s, Node* node )
{
  if ( d.known( names::port_name ) and s.published_ )
  {
    throw InteractPortAlreadyPublished( node->get_name(), port_name_ );
  }

  if ( not s.published_ )
  {
    d.update_value( names::port_name, port_name_ );
  }
}

void
interact_cont_in_proxy::State_::get( Dictionary& d ) const
{
  d[ names::published ] = published_;
  d[ names::port_width ] = port_width_;
}

void
interact_cont_in_proxy::State_::set( const Dictionary&, const Parameters_& )
{
}


/* ----------------------------------------------------------------
 * Default and copy constructor for node
 * ---------------------------------------------------------------- */

interact_cont_in_proxy::interact_cont_in_proxy()
  : DeviceNode()
  , P_()
  , S_()
{
}

interact_cont_in_proxy::interact_cont_in_proxy( const interact_cont_in_proxy& n )
  : DeviceNode( n )
  , P_( n.P_ )
  , S_( n.S_ )
{
}


/* ----------------------------------------------------------------
 * Node initialization functions
 * ---------------------------------------------------------------- */

void
interact_cont_in_proxy::init_buffers_()
{
}

void
interact_cont_in_proxy::pre_run_hook()
{
  // only publish the port once
  if ( not S_.published_ )
  {
    nest_interact::Setup* s = kernel().interact_manager.get_interact_setup();
    if ( s == 0 )
    {
      throw InteractSimulationHasRun( get_name() );
    }

    V_.MP_ = s->publishContInput( P_.port_name_ );

    if ( not V_.MP_->isConnected() )
    {
      throw InteractPortUnconnected( get_name(), P_.port_name_ );
    }

    if ( not V_.MP_->hasWidth() )
    {
      throw InteractPortHasNoWidth( get_name(), P_.port_name_ );
    }

    S_.port_width_ = V_.MP_->width();

    B_.data_ = std::vector< double >( S_.port_width_ );
    nest_interact::ArrayData data_map( static_cast< void* >( &( B_.data_[ 0 ] ) ), MPI_DOUBLE, 0, S_.port_width_ );

    V_.MP_->map( &data_map );
    S_.published_ = true;

    std::string msg =
      String::compose( "Mapping NEST Interact input port '%1' with width=%2.", P_.port_name_, S_.port_width_ );
    LOG( VerbosityLevel::INFO, "interact_cont_in_proxy::pre_run_hook()", msg.c_str() );
  }
}

void
interact_cont_in_proxy::get_status( Dictionary& d ) const
{
  P_.get( d );
  S_.get( d );

  d[ names::data ] = B_.data_;
}

void
interact_cont_in_proxy::set_status( const Dictionary& d )
{
  Parameters_ ptmp = P_;    // temporary copy in case of errors
  ptmp.set( d, S_, this );  // throws if BadProperty

  State_ stmp = S_;
  stmp.set( d, P_ );  // throws if BadProperty

  // if we get here, temporaries contain consistent set of properties
  P_ = ptmp;
  S_ = stmp;
}

}  // namespace nest

#endif
