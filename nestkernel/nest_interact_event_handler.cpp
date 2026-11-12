/*
 *  nest_interact_event_handler.cpp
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

#include "nest_interact_event_handler.h"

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
InteractEventHandler::InteractEventHandler()
  : interact_port_( 0 )
  , interact_perm_ind_( 0 )
  , published_( false )
  , portname_( "" )
  , acceptable_latency_( 0.0 )
  , max_buffered_( -1 )
{
}

InteractEventHandler::InteractEventHandler( std::string portname, double acceptable_latency, int max_buffered )
  : interact_port_( 0 )
  , interact_perm_ind_( 0 )
  , published_( false )
  , portname_( portname )
  , acceptable_latency_( acceptable_latency )
  , max_buffered_( max_buffered )
{
}

InteractEventHandler::~InteractEventHandler()
{
  if ( published_ )
  {
    if ( interact_perm_ind_ != 0 )
    {
      delete interact_perm_ind_;
    }
    if ( interact_port_ != 0 )
    {
      delete interact_port_;
    }
  }
}

void
InteractEventHandler::register_channel( size_t channel, Node* mp )
{
  if ( static_cast< size_t >( channel ) >= channelmap_.size() )
  {
    // all entries not explicitly set will be 0
    channelmap_.resize( channel + 1, 0 );
    eventqueue_.resize( channel + 1 );
  }
  if ( channelmap_[ channel ] != 0 )
  {
    throw InteractChannelAlreadyMapped( "InteractEventHandler", portname_, channel );
  }

  channelmap_[ channel ] = mp;
  indexmap_.push_back( channel );
}

void
InteractEventHandler::publish_port()
{
  if ( not published_ )
  {
    interact_port_ = kernel().interact_manager.get_interact_setup()->publishEventInput( portname_ );

    // NEST Interact wants seconds, NEST has miliseconds
    const double acceptable_latency_s = 0.001 * acceptable_latency_;

    if ( not interact_port_->isConnected() )
    {
      throw InteractPortUnconnected( "InteractEventHandler", portname_ );
    }

    if ( not interact_port_->hasWidth() )
    {
      throw InteractPortHasNoWidth( "InteractEventHandler", portname_ );
    }

    unsigned int interact_port_width = interact_port_->width();

    // check, if all mappings are within the valid range of port width
    // the maximum channel mapped - 1 == size of channelmap
    if ( channelmap_.size() > interact_port_width )
    {
      throw InteractChannelUnknown( "InteractEventHandler", portname_, channelmap_.size() - 1 );
    }

    // create the permutation index mapping
    interact_perm_ind_ = new nest_interact::PermutationIndex( &indexmap_.front(), indexmap_.size() );
    // map the port
    if ( max_buffered_ >= 0 )
    {
      interact_port_->map( interact_perm_ind_, this, acceptable_latency_s, max_buffered_ );
    }
    else
    {
      interact_port_->map( interact_perm_ind_, this, acceptable_latency_s );
    }

    std::string msg = String::compose( "Mapping NEST Interact input port '%1' with width=%2 , acceptable latency=%3 ms",
      portname_,
      interact_port_width,
      acceptable_latency_ );
    if ( max_buffered_ > 0 )
    {
      msg += String::compose( " and max buffered=%1 ticks", max_buffered_ );
    }
    msg += ".";
    LOG( VerbosityLevel::INFO, "InteractEventHandler::publish_port()", msg.c_str() );
  }
}

void
InteractEventHandler::operator()( double t, nest_interact::GlobalIndex channel )
{
  assert( channelmap_[ channel ] != 0 );
  eventqueue_[ channel ].push( t * 1e3 );  // NEST Interact uses seconds as time unit
}

void
InteractEventHandler::update( Time const& origin, const long from, const long to )
{
  for ( size_t channel = 0; channel < channelmap_.size(); ++channel )
  {
    if ( channelmap_[ channel ] != 0 )
    {
      while ( not eventqueue_[ channel ].empty() )
      {
        Time T = Time::ms( eventqueue_[ channel ].top() );

        if ( T > origin + Time::step( from ) - Time::ms( acceptable_latency_ )
          and T <= origin + Time::step( from + to ) )
        {
          SpikeEvent se;
          se.set_offset( Time( Time::step( T.get_steps() ) ).get_ms() - T.get_ms() );
          se.set_stamp( T );

          // deliver to the proxy for this channel
          channelmap_[ channel ]->handle( se );
          eventqueue_[ channel ].pop();  // remove the sent event from the queue
        }
        else
        {
          break;
        }
      }
    }
  }
}

}  // namespace nest

#endif /* #ifdef HAVE_NEST_INTERACT */
