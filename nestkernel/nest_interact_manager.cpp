/*
 *  nest_interact_manager.cpp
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

#include "nest_interact_manager.h"

// C includes:
#ifdef HAVE_MPI
#ifndef HAVE_NEST_INTERACT
#include <mpi.h>
#endif
#endif

// Includes from nestkernel:
#include "kernel_manager.h"


namespace nest
{

InteractManager::InteractManager()
{
#ifdef HAVE_NEST_INTERACT
  interact_setup = 0;
  interact_runtime = 0;
  interact_in_portlist_.clear();
#endif
}

void
InteractManager::initialize( const bool )
{
}

void
InteractManager::finalize( const bool )
{
}

void
InteractManager::set_status( const Dictionary& )
{
}

void
InteractManager::get_status( Dictionary& )
{
}

#ifdef HAVE_NEST_INTERACT

void
InteractManager::init_interact( int* argc, char** argv[] )
{
  int provided_thread_level;
  interact_setup = new nest_interact::Setup( *argc, *argv, MPI_THREAD_FUNNELED, &provided_thread_level );
}

void
InteractManager::enter_runtime( double h_min_delay )
{
  publish_interact_in_ports_();
  std::string msg = String::compose( "Entering NEST Interact runtime with tick = %1 ms", h_min_delay );
  LOG( VerbosityLevel::INFO, "InteractManager::enter_runtime", msg );

  // NEST Interact needs the step size in seconds
  // std::cout << "nest::MPIManager::enter_runtime\n";
  // std::cout << "timestep = " << h_min_delay*1e-3 << std::endl;
  if ( interact_runtime == 0 )
  {
    interact_runtime = new nest_interact::Runtime( interact_setup, h_min_delay * 1e-3 );
  }
}

#else /* #ifdef HAVE_NEST_INTERACT */

void
InteractManager::init_interact( int*, char*** )
{
}

void
InteractManager::enter_runtime( double )
{
}

#endif /* #ifdef HAVE_NEST_INTERACT */

void
InteractManager::interact_finalize()
{
#ifdef HAVE_NEST_INTERACT
  if ( interact_runtime == 0 )
  {
    // we need a Runtime object to call finalize(), so we create
    // one, if we don't have one already
    interact_runtime = new nest_interact::Runtime( interact_setup, 1e-3 );
  }

  interact_runtime->finalize();
  delete interact_runtime;
#else /* #ifdef HAVE_NEST_INTERACT */
#ifdef HAVE_MPI
  MPI_Finalize();
#endif
#endif /* #ifdef HAVE_NEST_INTERACT */
}

#ifdef HAVE_NEST_INTERACT

MPI_Comm
InteractManager::communicator()
{
  return interact_setup->communicator();
}

nest_interact::Setup*
InteractManager::get_interact_setup()
{
  return interact_setup;
}

nest_interact::Runtime*
InteractManager::get_interact_runtime()
{
  return interact_runtime;
}

void
InteractManager::advance_interact_time()
{
  interact_runtime->tick();
}

void
InteractManager::register_interact_in_port( std::string portname )
{
  std::map< std::string, InteractPortData >::iterator it;
  it = interact_in_portlist_.find( portname );
  if ( it == interact_in_portlist_.end() )
  {
    interact_in_portlist_[ portname ] = InteractPortData( 1, 0.0, -1 );
  }
  else
  {
    interact_in_portlist_[ portname ].n_input_proxies++;
  }
}

void
InteractManager::unregister_interact_in_port( std::string portname )
{
  std::map< std::string, InteractPortData >::iterator it;
  it = interact_in_portlist_.find( portname );
  if ( it == interact_in_portlist_.end() )
  {
    throw InteractPortUnknown( portname );
  }
  else
  {
    interact_in_portlist_[ portname ].n_input_proxies--;
  }

  if ( interact_in_portlist_[ portname ].n_input_proxies == 0 )
  {
    interact_in_portlist_.erase( it );
  }
}

void
InteractManager::register_interact_event_in_proxy( std::string portname, int channel, Node* mp )
{
  std::map< std::string, InteractEventHandler >::iterator it;
  it = interact_event_in_portmap_.find( portname );
  if ( it == interact_event_in_portmap_.end() )
  {
    InteractEventHandler tmp(
      portname, interact_in_portlist_[ portname ].acceptable_latency, interact_in_portlist_[ portname ].max_buffered );
    tmp.register_channel( channel, mp );
    interact_event_in_portmap_[ portname ] = tmp;
  }
  else
  {
    it->second.register_channel( channel, mp );
  }
}

void
InteractManager::register_interact_rate_in_proxy( std::string portname, int channel, Node* mp )
{
  std::map< std::string, InteractRateInHandler >::iterator it;
  it = interact_rate_in_portmap_.find( portname );
  if ( it == interact_rate_in_portmap_.end() )
  {
    InteractRateInHandler tmp( portname );
    tmp.register_channel( channel, mp );
    interact_rate_in_portmap_[ portname ] = tmp;
  }
  else
  {
    it->second.register_channel( channel, mp );
  }
}

void
InteractManager::set_interact_in_port_acceptable_latency( std::string portname, double latency )
{
  std::map< std::string, InteractPortData >::iterator it;
  it = interact_in_portlist_.find( portname );
  if ( it == interact_in_portlist_.end() )
  {
    throw InteractPortUnknown( portname );
  }
  else
  {
    interact_in_portlist_[ portname ].acceptable_latency = latency;
  }
}

void
InteractManager::set_interact_in_port_max_buffered( std::string portname, int maxbuffered )
{
  std::map< std::string, InteractPortData >::iterator it;
  it = interact_in_portlist_.find( portname );
  if ( it == interact_in_portlist_.end() )
  {
    throw InteractPortUnknown( portname );
  }
  else
  {
    interact_in_portlist_[ portname ].max_buffered = maxbuffered;
  }
}

void
InteractManager::publish_interact_in_ports_()
{
  for ( std::map< std::string, InteractEventHandler >::iterator it = interact_event_in_portmap_.begin();
    it != interact_event_in_portmap_.end();
    ++it )
  {
    it->second.publish_port();
  }

  for ( std::map< std::string, InteractRateInHandler >::iterator it = interact_rate_in_portmap_.begin();
    it != interact_rate_in_portmap_.end();
    ++it )
  {
    it->second.publish_port();
  }
}

void
InteractManager::update_interact_event_handlers( Time const& origin, const long from, const long to )
{
  for ( std::map< std::string, InteractEventHandler >::iterator it = interact_event_in_portmap_.begin();
    it != interact_event_in_portmap_.end();
    ++it )
  {
    it->second.update( origin, from, to );
  }

  for ( std::map< std::string, InteractRateInHandler >::iterator it = interact_rate_in_portmap_.begin();
    it != interact_rate_in_portmap_.end();
    ++it )
  {
    it->second.update( origin, from, to );
  }
}

#endif

}  // namespace nest
