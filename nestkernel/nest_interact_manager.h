/*
 *  nest_interact_manager.h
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

#ifndef NEST_INTERACT_MANAGER_H
#define NEST_INTERACT_MANAGER_H

#include "config.h"

#ifdef HAVE_NEST_INTERACT
#include <nest_interact.h>
#endif
#include <string>

// Includes from nestkernel:
#include "manager_interface.h"
#include "nest_types.h"

#ifdef HAVE_NEST_INTERACT
#include "nest_interact_event_handler.h"
#include "nest_interact_rate_in_handler.h"
#endif

namespace nest
{

/**
 * Encapsulate all calls to NEST Interact.
 */
class InteractManager : public ManagerInterface
{
public:
  void initialize( const bool ) override;
  void finalize( const bool ) override;
  void set_status( const Dictionary& ) override;
  void get_status( Dictionary& ) override;

  InteractManager();

  void init_interact( int* argc, char** argv[] );

  /**
   * Enter the runtime mode.
   *
   * This must be done before simulating. After having
   * entered runtime mode ports cannot be published anymore.
   * \param h_min_delay is the length of a time slice, after which
   * communication should take place.
   */
  void enter_runtime( double h_min_delay );

  /**
   * Advance the time of NEST Interact by 1 simulation step.
   */
  void advance_interact_time();

  void interact_finalize();  // called from MPIManager::mpi_finalize

#ifdef HAVE_NEST_INTERACT
  MPI_Comm communicator();

  nest_interact::Setup* get_interact_setup();
  nest_interact::Runtime* get_interact_runtime();

  /**
   * Register a NEST Interact input port (portname) with the port list.
   *
   * This will increment the counter of the respective entry in the
   * interact_in_portlist.
   */
  void register_interact_in_port( std::string portname );

  /**
   * Unregister a NEST Interact input port (portname) from the port list.
   * This will decrement the counter of the respective entry in the
   * interact_in_portlist and remove the entry if the counter is 0
   * after decrementing it.
   */
  void unregister_interact_in_port( std::string portname );

  /**
   * Register a node (of type interact_input_proxy) with a given NEST Interact
   * port (portname) and a specific channel.
   *
   * The proxy will be notified, if a NEST Interact event is being received on the respective
   * channel and port.
   */
  void register_interact_event_in_proxy( std::string portname, int channel, Node* mp );

  /**
   * Register a node (of type interact_input_proxy) with a given NEST Interact
   * port (portname) and a specific channel.
   *
   * The proxy will be notified, if a NEST Interact event is being received on the respective
   * channel and port.
   */
  void register_interact_rate_in_proxy( std::string portname, int channel, Node* mp );

  /**
   * Set the acceptable latency (latency) for a NEST Interact input port (portname).
   */
  void set_interact_in_port_acceptable_latency( std::string portname, double latency );
  void set_interact_in_port_max_buffered( std::string portname, int maxbuffered );
  /**
   * Data structure to hold variables and parameters associated with a port.
   */
  struct InteractPortData
  {
    InteractPortData( size_t n, double latency, int m )
      : n_input_proxies( n )
      , acceptable_latency( latency )
      , max_buffered( m )
    {
    }
    InteractPortData()
    {
    }
    size_t n_input_proxies;  // Counter for number of interact_input proxies
                             // connected to this port
    double acceptable_latency;
    int max_buffered;
  };

  /**
   * The mapping between NEST Interact input ports identified by portname
   * and the corresponding port variables and parameters.
   *
   * @see register_interact_in_port()
   * @see unregister_interact_in_port()
   */
  std::map< std::string, InteractPortData > interact_in_portlist_;

  /**
   * The mapping between NEST Interact input ports identified by portname
   * and the corresponding NEST Interact event handler.
   */
  std::map< std::string, InteractEventHandler > interact_event_in_portmap_;
  std::map< std::string, InteractRateInHandler > interact_rate_in_portmap_;

  /**
   * Publish all NEST Interact input ports that were registered using
   * register_interact_event_in_proxy().
   */
  void publish_interact_in_ports_();

  /**
   * Call update() for each of the registered NEST Interact event handlers
   * to deliver all queued events to the target interact_in_proxies.
   */
  void update_interact_event_handlers( Time const&, const long, const long );
#endif

private:
#ifdef HAVE_NEST_INTERACT
  nest_interact::Setup* interact_setup;      //!< pointer to a NEST Interact setup object
  nest_interact::Runtime* interact_runtime;  //!< pointer to a NEST Interact runtime object
#endif
};
}


#endif /* NEST_INTERACT_MANAGER_H */
