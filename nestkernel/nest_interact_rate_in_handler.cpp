/*
 *  nest_interact_rate_in_handler.cpp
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

#include "nest_interact_rate_in_handler.h"

#ifdef HAVE_NEST_INTERACT

// Includes from libnestutil:
#include "compose.hpp"
#include "logging.h"

// Includes from nestkernel:
#include "event.h"
#include "kernel_manager.h"
#include "nest_types.h"

namespace nest
{
InteractRateInHandler::InteractRateInHandler()
  : MP_( 0 )
  , published_( false )
  , port_name_( "" )
{
}

InteractRateInHandler::InteractRateInHandler( std::string portname )
  : MP_( 0 )
  , published_( false )
  , port_name_( portname )
{
}

InteractRateInHandler::~InteractRateInHandler()
{
  if ( published_ )
  {
    if ( MP_ != 0 )
    {
      delete MP_;
    }
  }
}

void
InteractRateInHandler::register_channel( int channel, Node* mp )
{
  if ( static_cast< size_t >( channel ) >= channelmap_.size() )
  {
    // all entries not explicitly set will be 0
    channelmap_.resize( channel + 1, 0 );
  }

  if ( channelmap_[ channel ] != 0 )
  {
    throw InteractChannelAlreadyMapped( "InteractRateInHandler", port_name_, channel );
  }

  channelmap_[ channel ] = mp;
}

void
InteractRateInHandler::publish_port()
{

  if ( not published_ )
  {
    nest_interact::Setup* s = kernel().interact_manager.get_interact_setup();
    if ( s == 0 )
    {
      throw InteractSimulationHasRun( "" );
    }

    MP_ = s->publishContInput( port_name_ );

    if ( not MP_->isConnected() )
    {
      throw InteractPortUnconnected( "", port_name_ );
    }

    if ( not MP_->hasWidth() )
    {
      throw InteractPortHasNoWidth( "", port_name_ );
    }

    port_width_ = MP_->width();

    data_ = std::vector< double >( port_width_ );

    for ( std::vector< double >::iterator it = data_.begin(); it != data_.end(); ++it )
    {
      *it = 0;
    }

    nest_interact::ArrayData data_map( static_cast< void* >( &( data_[ 0 ] ) ), MPI_DOUBLE, 0, port_width_ );

    MP_->map( &data_map );
    published_ = true;

    std::string msg =
      String::compose( "Mapping NEST Interact input port '%1' with width=%2.", port_name_, port_width_ );
    LOG( VerbosityLevel::INFO, "interact_rate_in_handler::publish_port()", msg.c_str() );
  }
}


void
InteractRateInHandler::update( Time const&, const long, const long )
{
  const size_t buffer_size = kernel().connection_manager.get_min_delay();
  std::vector< double > new_rates( buffer_size, 0.0 );

  for ( size_t channel = 0; channel < channelmap_.size(); ++channel )
  {
    if ( channelmap_[ channel ] != 0 )
    {
      std::fill( new_rates.begin(), new_rates.end(), data_[ channel ] );

      InstantaneousRateConnectionEvent rate_event;
      rate_event.set_coeffarray( new_rates );
      channelmap_[ channel ]->handle( rate_event );
    }
  }
}

}  // namespace nest

#endif /* #ifdef HAVE_NEST_INTERACT */
